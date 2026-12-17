#include <stdio.h>
#include <stdlib.h>

typedef struct Term {
    int coeff;
    int exp;
    struct Term *next;
} Term;

Term *createTerm(int coeff, int exp) {
    Term *node = (Term *)malloc(sizeof(Term));
    if (node == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    node->coeff = coeff;
    node->exp = exp;
    node->next = NULL;
    return node;
}

void insertTerm(Term **poly, int coeff, int exp) {
    if (coeff == 0) {
        return;
    }
    Term *node = createTerm(coeff, exp);
    if (*poly == NULL || (*poly)->exp < exp) {
        node->next = *poly;
        *poly = node;
        return;
    }
    Term *curr = *poly;
    Term *prev = NULL;
    while (curr != NULL && curr->exp > exp) {
        prev = curr;
        curr = curr->next;
    }
    if (curr != NULL && curr->exp == exp) {
        curr->coeff += coeff;
        free(node);
        return;
    }
    node->next = curr;
    if (prev != NULL) {
        prev->next = node;
    }
}

Term *readPolynomial(const char *name) {
    Term *poly = NULL;
    int n, c, e;
    printf("Enter number of terms in %s: ", name);
    if (scanf("%d", &n) != 1) {
        return NULL;
    }
    for (int i = 0; i < n; i++) {
        printf("  Term %d (coeff exp): ", i + 1);
        if (scanf("%d %d", &c, &e) == 2) {
            insertTerm(&poly, c, e);
        }
    }
    return poly;
}

Term *addPolynomials(const Term *p1, const Term *p2) {
    Term *result = NULL;
    while (p1 != NULL && p2 != NULL) {
        if (p1->exp > p2->exp) {
            insertTerm(&result, p1->coeff, p1->exp);
            p1 = p1->next;
        } else if (p2->exp > p1->exp) {
            insertTerm(&result, p2->coeff, p2->exp);
            p2 = p2->next;
        } else {
            insertTerm(&result, p1->coeff + p2->coeff, p1->exp);
            p1 = p1->next;
            p2 = p2->next;
        }
    }
    while (p1 != NULL) {
        insertTerm(&result, p1->coeff, p1->exp);
        p1 = p1->next;
    }
    while (p2 != NULL) {
        insertTerm(&result, p2->coeff, p2->exp);
        p2 = p2->next;
    }
    return result;
}

void displayPolynomial(const Term *poly) {
    if (poly == NULL) {
        printf("0\n");
        return;
    }
    int first = 1;
    while (poly != NULL) {
        if (poly->coeff != 0) {
            if (!first && poly->coeff > 0) {
                printf(" + ");
            } else if (poly->coeff < 0) {
                printf(first ? "-" : " - ");
            }
            int absCoeff = poly->coeff < 0 ? -poly->coeff : poly->coeff;
            if (poly->exp == 0) {
                printf("%d", absCoeff);
            } else if (poly->exp == 1) {
                printf("%dx", absCoeff);
            } else {
                printf("%dx^%d", absCoeff, poly->exp);
            }
            first = 0;
        }
        poly = poly->next;
    }
    if (first) {
        printf("0");
    }
    printf("\n");
}

void freePolynomial(Term *poly) {
    while (poly != NULL) {
        Term *temp = poly;
        poly = poly->next;
        free(temp);
    }
}

int main(void) {
    printf(" Polynomial Addition Using Singly Linked List :\n");
    Term *p1 = readPolynomial("Polynomial 1");
    Term *p2 = readPolynomial("Polynomial 2");
    Term *sum = addPolynomials(p1, p2);

    printf("\nPolynomial 1: ");
    displayPolynomial(p1);
    printf("Polynomial 2: ");
    displayPolynomial(p2);
    printf("Sum         : ");
    displayPolynomial(sum);

    freePolynomial(p1);
    freePolynomial(p2);
    freePolynomial(sum);
    return 0;
}
