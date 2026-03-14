// Enter your student ID and Fullname

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct st_class{
	int code;		// class code
	char name[30]; 	// class name
	int unit;		// credites
	int grading;	// grading (1:A+~F, 2:P/F)
};

char kname[2][10] = {"A+~F", "P/F"}; // String for grading

// Functions provided
int loadData(struct st_class* c[]); // Load all class list from data file.
void printAllClasses(struct st_class* c[], int csize); // Print all class list
void findClasses(char* name, struct st_class* c[], int csize); // Search a class by name from the list
void saveAllClasses(struct st_class* c[], int csize); // Save all class list

// Functions for modifying
int addNewClass(struct st_class* c[], int csize); // Add a class into the list
void editClass(struct st_class* c[], int csize); // Modify a class in the list

// Functions for making
int applyMyClasses(int my[], int msize, struct st_class* c[], int csize); // Apply a class
void printMyClasses(int my[], int msize, struct st_class* c[], int csize); // Print my classes
void saveMyClass(int my[], int msize, struct st_class* c[], int csize); // Save my classes


int main(void) {
	int no;	// menu number 
	struct st_class* classes[50]; // Class list (max. 50 classes)

	int myclass[10]; // My classes (max. 10 classes of code)
	int mycount = 0; // Amount of my classes

	srand(time(0));
	int count = loadData(classes);
	printf("> Load %d classes.\n", count);

	while(1){
		printf("\n> Menu 1.List 2.Add 3.Modify 4.Search 5.Apply 6.My classes 7.Save 0.Quit\n");
		printf(">> Menu? > ");
		scanf("%d", &no);

		if(no == 1){ 
			printf("> 1.Class list (%d classes)\n", count);
			printAllClasses(classes, count);
		}
		else if(no == 2){ 
			printf("> 2.Add a Class\n");
			count = addNewClass(classes, count);
		}
		else if(no == 3){ 
			printf("> 3.Modify a Class\n");
			editClass(classes, count);
		}
		else if(no == 4){
			printf("> 4.Search a Class\n");
			printf(">> Enter class name > ");
			char name[30];
			scanf("%s", name);
			findClasses(name, classes, count);
		}
		else if(no == 5){
			printf("> 5.Apply a class\n");
			mycount = applyMyClasses(myclass, mycount, classes, count);
			printf("%d classes has been applied.\n", mycount);
		}
		else if(no == 6){
			printf("> 6.My classes\n");
			printMyClasses(myclass, mycount, classes, count);
		}
		else if(no == 7){
			printf("> 7.Save\n");
			saveMyClass(myclass, mycount, classes, count);
			printf("\n> All my classes ware saved to my_classes.txt.\n");
			saveAllClasses(classes, count);
			printf("\n> All of class list ware saved to classes.txt.\n");
		}
		else break;
	}
	return 0;
}

int loadData(struct st_class* c[]){
	int count=0;
	FILE* file;

	file=fopen("classes.txt", "r");
	while(!feof(file)){
		c[count] = (struct st_class*)malloc(sizeof(struct st_class));
		int r = fscanf(file, "%d %s %d %d", &(c[count]->code),c[count]->name, &(c[count]->unit), &(c[count]->grading));
		if(r < 4) break;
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

// You must complete these functions.
int addNewClass(struct st_class* c[], int csize){
	// Caution : Don't allow the duplicate class code.
	int code;
	printf(">> code number > ");
	scanf("%d", &code);
	
	// 중복 코드 검사
	for(int i = 0; i < csize; i++){
		if(c[i]->code == code){
			printf("Error: 이미 등록된 과목 코드(%d)입니다. 추가할 수 없습니다.\n", code);
			return csize; // 늘어나지 않은 원래 크기 리턴
		}
	}

	struct st_class* p = (struct st_class*)malloc(sizeof(struct st_class));
	p->code = code; // 위에서 입력받은 코드 할당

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

	// You must complete this section.
	// 과목 코드 검색 및 포인터 할당
	for(int i = 0; i < csize; i++){
		if(c[i]->code == code){
			p = c[i];
			break;
		}
	}
	
	// 과목 코드가 존재하지 않는 경우의 예외 처리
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

// You must make all these functions.

int applyMyClasses(int my[], int msize, struct st_class* c[], int csize){
	int code;
	
	while(1){
		printf(">> 수강신청할 과목 코드를 입력하세요 (종료는 0) > ");
		scanf("%d", &code);
		
		if(code == 0) break;
		
		// 1. 교과목 목록에 존재하는 코드인지 검사
		int found_index = -1;
		for(int i = 0; i < csize; i++){
			if(c[i]->code == code){
				found_index = i;
				break;
			}
		}
		if(found_index == -1){
			printf("Error: 존재하지 않는 과목 코드입니다.\n");
			continue;
		}
		
		// 2. 이미 수강신청한 과목인지 중복 검사
		int is_duplicate = 0;
		for(int i = 0; i < msize; i++){
			if(my[i] == code){
				is_duplicate = 1;
				break;
			}
		}
		if(is_duplicate){
			printf("Error: 이미 수강신청이 완료된 과목입니다.\n");
			continue;
		}
		
		// 3. 배열 공간이 가득 찼는지 검사 (main에서 크기 10으로 선언됨)
		if(msize >= 10){
			printf("Error: 최대 수강 과목 수(10개)를 초과할 수 없습니다.\n");
			break;
		}
		
		// 수강신청 목록에 추가
		my[msize] = code;
		msize++;
		printf("> [%d] %s 과목이 수강신청 되었습니다.\n", c[found_index]->code, c[found_index]->name);
	}
	
	return msize; // 변경된 수강과목 개수 리턴
}

void printMyClasses(int my[], int msize, struct st_class* c[], int csize){
	if(msize == 0){
		printf("> 수강신청한 과목이 없습니다.\n");
		return;
	}
	
	int total_unit = 0;
	
	for(int i = 0; i < msize; i++){
		for(int j = 0; j < csize; j++){
			if(my[i] == c[j]->code){
				printf("[%d] %s [credit %d - %s]\n", c[j]->code, c[j]->name, c[j]->unit, kname[c[j]->grading-1]);
				total_unit += c[j]->unit;
				break;
			}
		}
	}
	printf("> 총 수강 과목: %d개, 총 수강 학점: %d학점\n", msize, total_unit);
}

void saveMyClass(int my[], int msize, struct st_class* c[], int csize){
	FILE* file = fopen("my_classes.txt", "w");
	if(file == NULL){
		printf("Error: my_classes.txt 파일을 생성할 수 없습니다.\n");
		return;
	}
	
	int total_unit = 0;
	int grade_unit = 0; // A+~F 학점 합산
	int pf_unit = 0;    // P/F 학점 합산
	
	fprintf(file, "=== 내 수강신청 목록 ===\n");
	for(int i = 0; i < msize; i++){
		for(int j = 0; j < csize; j++){
			if(my[i] == c[j]->code){
				fprintf(file, "%d %s %d %s\n", c[j]->code, c[j]->name, c[j]->unit, kname[c[j]->grading-1]);
				
				total_unit += c[j]->unit;
				if(c[j]->grading == 1) grade_unit += c[j]->unit;
				else pf_unit += c[j]->unit;
				break;
			}
		}
	}
	
	fprintf(file, "\n=== 요약 정보 ===\n");
	fprintf(file, "총 수강과목 수: %d개\n", msize);
	fprintf(file, "총 수강학점: %d학점\n", total_unit);
	fprintf(file, "평가방식별 수강학점 - A+~F: %d학점, P/F: %d학점\n", grade_unit, pf_unit);
	
	fclose(file);
}