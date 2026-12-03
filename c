#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// STEP 1: Define structures

struct date {
int year;
int month;
int day;
};

struct student {
int number;
char name[10];
double grade;
struct date *birthday;
struct student *next;
};

// STEP 2: Create student function

struct student *create_student(int number, char name[],
double grade,
int year, int month, int day) {

struct student *s;

s = malloc(sizeof(struct student));

if (s == NULL) {
return NULL;
}

s->birthday = malloc(sizeof(struct date));

if (s->birthday == NULL) {
free(s);
return NULL;
}

s->number = number;
strcpy(s->name, name);
s->grade = grade;

s->birthday->year = year;
s->birthday->month = month;
s->birthday->day = day;

s->next = NULL;

return s;
}

// Function to free the linked list

void free_list(struct student *head) {

struct student *p = head;

while (p != NULL) {

struct student *next = p->next;

free(p->birthday);
free(p);

p = next;
}
}

// MAIN FUNCTION

int main() {

// STEP 3: Create first three students

struct student *head;
struct student *second;
struct student *third;
struct student *fourth;

head = create_student(202611111, "Park", 3.42,
2005, 3, 15);

if (head == NULL) {
return 1;
}

second = create_student(202622222, "Kim", 4.31,
2004, 11, 2);

if (second == NULL) {
free_list(head);
return 1;
}

head->next = second;

third = create_student(202633333, "Lee", 2.98,
2006, 7, 21);

if (third == NULL) {
free_list(head);
return 1;
}

second->next = third;

// STEP 4: Read fourth student's information

int number;
char name[10];
double grade;

int year;
int month;
int day;

scanf("%d %9s %lf", &number, name, &grade);

scanf("%d %d %d", &year, &month, &day);

fourth = create_student(number, name, grade,
year, month, day);

if (fourth == NULL) {
free_list(head);
return 1;
}

// STEP 5: Link all four students

third->next = fourth;
fourth->next = NULL;

// STEP 6: Traverse linked list

struct student *p;
struct student *best = head;

double total = 0.0;
int i = 1;

for (p = head; p != NULL; p = p->next) {

printf("Student %d: %d %s %.2f %04d-%02d-%02d\n",
i,
p->number,
p->name,
p->grade,
p->birthday->year,
p->birthday->month,
p->birthday->day);

total += p->grade;

if (p->grade > best->grade) {
best = p;
}

i++;
}

// STEP 7: Print total, average and best student

printf("Total: %.2f\n", total);

printf("Average: %.2f\n", total / 4);

printf("Best: %s\n", best->name);

// STEP 8: Free all allocated memory

free_list(head);

return 0;
}

