#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct cvor {
	int Element;
	struct cvor* Next;
};

int Push(int x, struct cvor *p);
int Pop(struct cvor* p);

int Citanje(struct cvor *p);

int main() {

	struct cvor Head;
	Head.Next = NULL;

    Citanje(&Head);

	return 0;
}

int Push(int x, struct cvor* p) {

	struct cvor* q = (struct cvor*)malloc(sizeof(struct cvor));
	if (q == NULL) {
		printf("Greska!");
		return 0;
	}

	q->Element = x;
	q->Next = p->Next;
	p->Next = q;

	return 0;
}

int Pop(struct cvor* p) {

	int broj = p->Next->Element;

	struct cvor* temp = p->Next;
	p->Next = temp->Next;
	free(temp);
	
	return broj;

}

int Citanje(struct cvor* p) {

    FILE* f;
    int znak;
    int a, b, rezultat;

    f = fopen("postfix.txt", "r");

    if (f == NULL) {
        printf("Greska!");
        return -1;
    }

    while ((znak = getc(f)) != EOF) {

        if (isdigit(znak)) {
            Push(znak - '0', p);
        }
        else if (isspace(znak)) {
            continue;
        }
        else {

            b = Pop(p);
            a = Pop(p);

            switch (znak) {

            case '+':
                rezultat = a + b;
                break;

            case '-':
                rezultat = a - b;
                break;

            case '*':
                rezultat = a * b;
                break;

            case '/':
                if (b == 0) {
                    printf("Dijeljenje s nulom!");
                    fclose(f);
                    return -1;
                }

                rezultat = a / b;
                break;
            }

            Push(rezultat, p);
        }
    }

    fclose(f);

    printf("Rezultat: %d", Pop(p));

    return 0;
}
