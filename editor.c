#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

typedef struct Line {
    char *text;
    struct Line *next;
} Line;

int main(void) {
    Line *head = NULL;
    char *buf = NULL;
    size_t cap = 0;
    while (getline(&buf, &cap, stdin) >= 0) {
        buf[strcspn(buf,"\r\n")] = 0;
        if (!strcmp(buf,"quit")) break;
        if (!strcmp(buf,"help")) {
            puts("insert N TEXT | replace N TEXT | delete N | print | save PATH | quit");
            continue;
        }
        if (!strcmp(buf,"print")) {
            size_t n = 1;
            for (Line *p=head; p; p=p->next) printf("%zu  %s\n", n++, p->text);
            continue;
        }
        if (!strncmp(buf,"save ",5) && buf[5]) {
            FILE *f = fopen(buf+5,"wx");
            if (!f) { perror("save"); continue; }
            int failed = 0;
            for (Line *p=head; p; p=p->next)
                if (fprintf(f,"%s\n",p->text)<0) failed=1;
            if (fclose(f) || failed) puts("Write failed");
            else puts("Saved");
            continue;
        }
        char *arg = strchr(buf,' ');
        if (!arg) { puts("Type help"); continue; }
        *arg++ = 0;
        int add = !strcmp(buf,"insert"), del = !strcmp(buf,"delete");
        if (!add && !del && strcmp(buf,"replace")) { puts("Type help"); continue; }
        char *end;
        errno=0;
        long n = strtol(arg,&end,10);
        if (errno || n<1 || (del ? *end!=0 : *end!=' ')) {
            puts("Invalid arguments"); continue;
        }
        // The link may be the head pointer or a predecessor's next field.
        Line **link = &head;
        while (n>1 && *link) { link=&(*link)->next; --n; }
        if (n>1 || (!add && !*link)) { puts("No such line"); continue; }
        if (del) {
            Line *old=*link;
            *link=old->next;
            free(old->text);
            free(old);
        } else {
            char *copy=strdup(end+1);
            if (!copy) { perror("text"); continue; }
            if (add) {
                Line *node=malloc(sizeof *node);
                if (!node) { free(copy); perror("line"); continue; }
                *node=(Line){copy,*link};
                *link=node;
            } else {
                free((*link)->text);
                (*link)->text=copy;
            }
        }
    }
    free(buf);
    while (head) {
        Line *old=head;
        head=head->next;
        free(old->text);
        free(old);
    }
    return 0;
}
