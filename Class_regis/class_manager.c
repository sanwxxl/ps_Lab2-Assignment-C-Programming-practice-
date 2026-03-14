#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "class_manager.h"

// 전역 변수 실제 정의 (여기서 한 번만 초기화합니다)
char kname[2][10] = {"A+~F", "P/F"};

int loadData(struct st_class* c[]){
    int count=0;
    FILE* file;

    file=fopen("classes.txt", "r");
    if(file == NULL) return 0; // 파일이 없을 경우 예외 처리 추가
    while(!feof(file)){
        c[count] = (struct st_class*)malloc(sizeof(struct st_class));
        int r = fscanf(file, "%d %s %d %d", &(c[count]->code),c[count]->name, &(c[count]->unit), &(c[count]->grading));
        if(r < 4) {
            free(c[count]); // 할당 해제
            break;
        }
        count++;
    }
    fclose(file);
    return count;
}

void printAllClasses(struct st_class* c[], int csize){
    for(int i=0; i<csize; i++){
        printf("[%d] %s [credit %d - %s]\n",c[i]->code, c[i]->name, c[i]->unit, kname[c[i]->grading-1]);
    }
}

void saveAllClasses(struct st_class* c[], int csize){
    FILE* file;
    file = fopen("classes.txt", "w");
    for(int i=0; i<csize; i++){
        fprintf(file, "%d %s %d %d\n",c[i]->code, c[i]->name, c[i]->unit, c[i]->grading);
    }
    fclose(file);   
}

void findClasses(char* name, struct st_class* c[], int csize){
    int count = 0;
    printf("Searching (keyword : %s)\n", name);
    for(int i=0; i<csize; i++){
        if(strstr(c[i]->name, name)){
            printf("[%d] %s [credit %d - %s]\n",c[i]->code, c[i]->name, c[i]->unit, kname[c[i]->grading-1]);
            count++;
        }
    }
    printf("%d classes found.\n", count);
}

int addNewClass(struct st_class* c[], int csize){
    int code;
    printf(">> code number > ");
    scanf("%d", &code);
    
    //(추가한 부분) 중복 코드 판별 시스템
    for(int i = 0; i < csize; i++){
        if(c[i]->code == code){ // 만약 (code가 중복일 경우){
            printf("Error: 이미 등록된 과목 코드(%d)입니다. 추가할 수 없습니다.\n", code); 
            return csize;
            //알리고 csize를 값 변경 없이 그대로 리턴
        }
    }

    
    struct st_class* p = (struct st_class*)malloc(sizeof(struct st_class));
    // (추가한 부분) 검사가 끝난 과목 코드를 구조체에 추가
    p->code = code;

    
    printf(">> class name > ");
    scanf("%s", p->name);
    printf(">> credits > ");
    scanf("%d", &(p->unit));
    printf(">> grading (1: A+~F, 2: P/F) > ");
    scanf("%d", &(p->grading));

    c[csize] = p;
    return csize+1;
}

void editClass(struct st_class* c[], int csize){
    struct st_class* p = NULL;
    int code;
    printf(">> Enter a code of class > ");
    scanf("%d", &code);

    //(추가한 부분) 과목 코드 검색 및 포인터 할당
    // 입력받은 코드가 교과목 배열(c)에 있는지 for문을 통해 하나씩 확인
    for(int i = 0; i < csize; i++){
        if(c[i]->code == code){
            p = c[i]; //있으면? 
            break; //중지
        }
    }

    //(추가한 부분)과목코드가 존재하지 않을 경우 오류 메세지 추가
    //루프를 다 돌았는데 p가 Null이면 = 과목을 찾을 수 없다는 뜻.
    if(p == NULL){ 
        printf("Error: 입력하신 과목 코드(%d)를 찾을 수 없습니다.\n", code);
        return;
    }

    printf("> Current: [%d] %s [credits %d - %s]\n",p->code, p->name, p->unit, kname[p->grading-1]);
    printf("> Enter new class name > ");
    scanf("%s", p->name);
    printf("> Enter new credits > ");
    scanf("%d", &(p->unit));
    printf("> Enter new grading(1:Grade, 2: P/F) > ");
    scanf("%d", &(p->grading));

    printf("> Modified.\n");
}