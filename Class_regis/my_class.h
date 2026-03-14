#ifndef MY_CLASS_H
#define MY_CLASS_H

#include "class_manager.h" // 교과목 구조체를 사용하기 위해 포함

// Functions
int applyMyClasses(int my[], int msize, struct st_class* c[], int csize);
void printMyClasses(int my[], int msize, struct st_class* c[], int csize);
void saveMyClass(int my[], int msize, struct st_class* c[], int csize);

#endif