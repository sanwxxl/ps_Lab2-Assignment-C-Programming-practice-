#include <stdio.h>
#include "my_class.h"

int applyMyClasses(int my[], int msize, struct st_class* c[], int csize){
    int code;
    
    //여러가지 과목을 연속으로 신청할 수 있게끔 구성
    while(1){
        printf(">> 수강신청할 과목 코드를 입력하세요 (종료는 0) > ");
        scanf("%d", &code);
        
        if(code == 0) break; //0입력시 escape
        
        //교과목에 있는 코드인지 검증
        int found_index = -1; //찾은 과목의 배열 인덱스를 저장하는 변수
        for(int i = 0; i < csize; i++){
            if(c[i]->code == code){
                found_index = i; //과목을 찾으면 인덱스를 저장하고
                break;
            }
        }
        if(found_index == -1){ //여전히 -1이면 과목이 없다는 뜻이다.
            printf("Error: 존재하지 않는 과목 코드입니다.\n");
            continue;
        }
        
        //이미 수강하고 있는 과목인지 검증
        int is_duplicate = 0; //중복 여부 체크하는 변수
        for(int i = 0; i < msize; i++){
            if(my[i] == code){
                is_duplicate = 1; //이미 신청한 코드가 발견되면 1(True)로 세팅
                break;
            }
        }
        if(is_duplicate){ //변수가 True면
            printf("Error: 이미 수강신청이 완료된 과목입니다.\n");
            continue;
        }
        
        if(msize >= 10){ //수강 과목이 초과될 경우 추가
            printf("Error: 최대 수강 과목 수(10개)를 초과할 수 없습니다.\n");
            break;
        }
        
        //모든 검증 통과시 ==> 자기의 수강 목록에 추가
        my[msize] = code;
        msize++; //수강과목 +1
        printf("> [%d] %s 과목이 수강신청 되었습니다.\n", c[found_index]->code, c[found_index]->name);
    }
    return msize;
}

void printMyClasses(int my[], int msize, struct st_class* c[], int csize){
    //수강 과목이 0개일 경우 생성
    if(msize == 0){
        printf("> 수강신청한 과목이 없습니다.\n");
        return;
    }
    
    int total_unit = 0; //총 수강 학점 변수
    
    //내 수강 과목 코드와 교과목 목록 코드를 비교
    for(int i = 0; i < msize; i++){
        for(int j = 0; j < csize; j++){
            if(my[i] == c[j]->code){ //코드가 같을 경우 그 과목의 세부정보 출력
                printf("[%d] %s [credit %d - %s]\n", c[j]->code, c[j]->name, c[j]->unit, kname[c[j]->grading-1]);
                total_unit += c[j]->unit; //and 총 학점에 점수 누적시키기
                break;
            }
        }
    }
    printf("> 총 수강 과목: %d개, 총 수강 학점: %d학점\n", msize, total_unit);
}

void saveMyClass(int my[], int msize, struct st_class* c[], int csize){
    //파일을 출력하기 위해 w(쓰기모드)로 file 오픈
    FILE* file = fopen("my_classes.txt", "w");
    if(file == NULL){
        printf("Error: my_classes.txt 파일을 생성할 수 없습니다.\n");
        return;
    }
    
    //총 수강학점, Grade과목들 학점, P/F과목들 학점 변수
    int total_unit = 0;
    int grade_unit = 0;
    int pf_unit = 0;
    
    fprintf(file, "=== 내 수강신청 목록 ===\n");

    //출력(print) 함수와 동일한 원리로 내 수강 코드를 이용해 전체 정보 탐색
    for(int i = 0; i < msize; i++){
        for(int j = 0; j < csize; j++){
            if(my[i] == c[j]->code){
                //터미널 대신 파일에 정보 기록
                fprintf(file, "%d %s %d %s\n", c[j]->code, c[j]->name, c[j]->unit, kname[c[j]->grading-1]);
                
                //학점 누적 계산 for 요약 정보
                total_unit += c[j]->unit;
                if(c[j]->grading == 1) grade_unit += c[j]->unit;
                else pf_unit += c[j]->unit;
                break;
            }
        }
    }

    //요약 출력
    fprintf(file, "\n=== 요약 정보 ===\n");
    fprintf(file, "총 수강과목 수: %d개\n", msize);
    fprintf(file, "총 수강학점: %d학점\n", total_unit);
    fprintf(file, "평가방식별 수강학점 - A+~F: %d학점, P/F: %d학점\n", grade_unit, pf_unit);
    
    fclose(file); //파일 닫기
}