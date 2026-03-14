#ifndef CLASS_MANAGER_H
#define CLASS_MANAGER_H

struct st_class {
    int code;       // class code
    char name[30];  // class name
    int unit;       // credites
    int grading;    // grading (1:A+~F, 2:P/F)
};

// 전역 변수 외부 참조 선언
extern char kname[2][10];

// Functions
int loadData(struct st_class* c[]);
void printAllClasses(struct st_class* c[], int csize);
void findClasses(char* name, struct st_class* c[], int csize);
void saveAllClasses(struct st_class* c[], int csize);
int addNewClass(struct st_class* c[], int csize);
void editClass(struct st_class* c[], int csize);

#endif