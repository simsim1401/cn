#include <stdio.h>
#include <string.h>

struct dob {
    int day;
    int month;
    int year;
};

struct student_info {
    int roll_no;
    char name[50];
    float CGPA;
    struct dob age;
};

void displayByValue(struct student_info s) {
    printf("Call-by-Value:\nRoll: %d, Name: %s, CGPA: %.2f, DOB: %02d-%02d-%d\n",
        s.roll_no, s.name, s.CGPA, s.age.day, s.age.month, s.age.year);
}

void displayByAddress(struct student_info *s) {
    printf("Call-by-Address:\nRoll: %d, Name: %s, CGPA: %.2f, DOB: %02d-%02d-%d\n",
        s->roll_no, s->name, s->CGPA, s->age.day, s->age.month, s->age.year);
}

int main() {
    struct student_info student;

    student.roll_no = 101;
    strcpy(student.name, "Simmi");
    student.CGPA = 9.2;
    student.age.day = 29;
    student.age.month = 7;
    student.age.year = 2004;

    displayByValue(student);
    displayByAddress(&student);

    return 0;
}
