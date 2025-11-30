#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define PATH "info.txt"
#define BACK "Back"
#define Max_Len 2
//<functions>
//movie data
void get_data();
void test_get_data();
void convert_data();
void save_data();

//input data
void in_name(); //사용자로 부터 예매할 영화를 입력받는 함수
void in_time(); //사용자로 부터 예매할 시간을 입력받는 함수
void in_count(); //사용자로 부터 예매할 좌석 수를 입력받는 함수
void in_seat(); //사용자로 부터 예매할 좌석 정보를 입력받는 함수

//print data
void print_movie(); //화면에 영화 이름을 출력해주는 함수
void print_time(); //화면에 영화 시간대를 출력해주는 함수
void print_seats(); //화면에 좌석 예매 현황을 출력해주는 함수
void print_final(); //화면에 최종 예매 결과를 출력해주는 함수

//<variables>
//count variable
short count_movie; //영화의 개수
short count_time; //시간대 개수
short count_row; //좌석 행 개수
short count_col; //좌석 열 개수

//user input variable
short num_movie; //사용자가 선택한 영화 번호
short num_time; //사용자가 선택한 영화 시간
short num_book; //사용자가 예매할 좌석 수
char table_book[3][4]; //예매하기로 한 좌석 좌표 저장

struct movie
{
    char name[99];
    char time[2][99];
    char seat[2][99][99];
    int  left_seat[2];
}movie[99];

int main()
{
    get_data(); //get data from file
    //test_get_data(); //input test
    screen_clear();
    printf(" <영화 표 예매 프로그램>\n\n");
    in_name();
    printf("\n\n");
    in_time();
    printf("\n\n");
    in_count();
    screen_clear();
    in_seat();
    print_final();
    save_data();
    return 0;
}

//<movie data functions>
void get_data()
{
    FILE *fp; //파일 포인터 fp 선언
    fp = fopen(PATH,"r"); //읽기 모드로 파일 열기
    if(fp==NULL) { //파일 포인터가 비었음 == 해당 파일 없음
        printf("영화 정보를 불러올 수 없습니다.\n");
    }
    else { //해당 파일 있음
        printf("영화 정보를 성공적으로 불러왔습니다.\n");
        //get data start
        count_movie=0;
        count_row=0;
        count_col=0;
        fscanf(fp,"%hd %hd %hd %hd",&count_movie,&count_time,&count_row,&count_col);
        //영화에 대한 정보 입력
        fscanf(fp,"%*c");
        for(int i=0;i<count_movie;i++)
        {
            //get name
            fgets(movie[i].name,sizeof(movie[i].name),fp);
            movie[i].name[strlen(movie[i].name)-1] = '\0';
            char tmp_time[99];
            //get times
            fgets(tmp_time,sizeof(tmp_time),fp);
            //slice times
            for(int j=0;j<11;j++)
            {
                movie[i].time[0][j] = tmp_time[j];
                movie[i].time[1][j] = tmp_time[j+12];
            }
            movie[i].left_seat[0] = 0;
            movie[i].left_seat[1] = 0;
            //get seat info
            //첫 시간대 좌석 정보 입력
            for(int j=0;j<count_row;j++)
            {
                fgets(movie[i].seat[0][j],sizeof(movie[i].seat[0][j]),fp);
                movie[i].seat[0][j][count_col]='\0';
                for(int k=0;k<count_col;k++)
                {
                    if(movie[i].seat[0][j][k] == '0') //비어있는 상태
                        movie[i].left_seat[0]++; //빈 좌석 수 ++
                    else //이미 예매된 상태
                        movie[i].seat[0][j][k] = 'H'; //배열에 'H'로 저장
                }
            }
            //두 번째 시간대 좌석 정보 입력
            for(int j=0;j<count_row;j++)
            {
                fgets(movie[i].seat[1][j],sizeof(movie[i].seat[1][j]),fp);
                movie[i].seat[1][j][count_col]='\0';
                for(int k=0;k<count_col;k++)
                {
                    if(movie[i].seat[1][j][k] == '0') //비어있는 상태
                        movie[i].left_seat[1]++; //빈 좌석 수 ++
                    else //이미 예매된 상태
                        movie[i].seat[1][j][k] ='H'; //배열에 'H'로 저장
                }
            }
        }
        fclose(fp); //get data finish
        //파일 닫기
    }
}

void test_get_data()
{
    //input test field
    for(int i=0;i<count_movie;i++)
    {
        printf("%s\n",movie[i].name);
        printf("%s\n",movie[i].time[0]);
        for(int j=0;j<count_row;j++)
        {
            printf("%s\n",movie[i].seat[0][j]);
        }
        printf("left seats : %d\n",movie[i].left_seat[0]);
        printf("%s\n",movie[i].time[1]);
        for(int j=0;j<count_row;j++)
        {
            printf("%s\n",movie[i].seat[1][j]);
        }
        printf("left seats : %d\n",movie[i].left_seat[1]);
    }
}

void convert_data()
{
    for(int i=0;i<count_movie;i++) { //처음부터 끝까지의 모든 영화
        for(int j=0;j<count_movie;j++) { //처음부터 끝까지의 모든 시간
            for(int k=0;k<count_row;k++) { //처음부터 끝까지의 모든 행
                for(int l=0;l<count_col;l++) { //처음부터 끝까지의 모든 열
                    char *pos = &movie[i].seat[j][k][l]; //현재 좌석 한칸의 정보
                    if(*pos == 'H' || *pos == 'P') { //해당 좌석이 이미 예매 됬었거나, 이번에 예매 됬는가?
                        *pos = '1'; //파일에 저장하기 위해 '1' 통일.
                    }
                }
            }
        }
    }
}

void save_data()
{
    convert_data(); //파일에 저장하기 위해 형식 맞춤.
    char buffer[99]; //임시 버퍼.
    FILE *fp; //파일 포인터 fp 선언
    fp = fopen(PATH,"w"); //쓰기 모드로 파일 열기
    snprintf(buffer,sizeof(buffer),"%d %d %d %d\n",count_movie,count_time,count_row,count_col);
    //해당 혁식으로 버퍼에 문자열 저장하기
    fputs(buffer,fp); //파일에 버퍼 문자열 쓰기
    for(int i=0;i<count_movie;i++)
    {
        snprintf(buffer,sizeof(buffer),"%s\n",movie[i].name); //해당 혁식으로 버퍼에 문자열 저장하기
        fputs(buffer,fp); //파일에 버퍼 문자열 쓰기
        for(int j=0;j<count_time;j++)
        {
            snprintf(buffer,sizeof(buffer),"%s ",movie[i].time[j]); //해당 혁식으로 버퍼에 문자열 저장하기
            fputs(buffer,fp); //파일에 버퍼 문자열 쓰기
        }
        fputc('\n',fp); //파일 줄 넘기기
        for(int j=0;j<count_time;j++)
        {
            for(int k=0;k<count_row;k++)
            {
            snprintf(buffer,sizeof(buffer),"%s\n",movie[i].seat[j][k]); //해당 혁식으로 버퍼에 문자열 저장하기
            fputs(buffer,fp); //파일에 버퍼 문자열 쓰기
            }
        }
    }
    fclose(fp); //파일 닫기
}

//<print functions>
void screen_clear()
{
    system("clear"); //터미널 창 깨끗하게 하기
}

void print_movie()
{
    for(int i=0;i<count_movie;i++)
    {
        printf("%d %s\n",i+1,movie[i].name); //순서, 영화 이름 출력
    }
}
void print_time()
{
    for(int i=0;i<count_time;i++)
    {
        printf("%d %s (남은 좌석 수 : %2d석)\n",i+1,movie[num_movie].time[i],movie[num_movie].left_seat[i]);
        //해당 시간대에 남은 좌석 수 출력
    }
}

void print_seats()
{
    printf("<%s> %s\n\n",movie[num_movie].name,movie[num_movie].time[num_time]);
    //영화 이름, 시간 정보 보여주기
    printf("  ");
    for(int i=1;i<=count_col;i++) {
        printf("%d ",i); //열 이름 출력
    }
    printf("\n");
    for(int i=0;i<count_row;i++) {
        printf("%c ",65+i); //행 이름 출력
        for(int j=0;j<count_col;j++) {
            printf("%c ",movie[num_movie].seat[num_time][i][j]); //좌석 정보 출력
        }
        printf("\n");
    }
}

void print_final()
{
    screen_clear();
    print_seats(); //예매 후 좌석 현황 출력
    for(int i=0;i<num_book;i++)
    {
        printf("%s ",table_book[i]);
    }
    printf("좌석을 예매 하셨습니다.\n"); //사용자가 예매한 좌표 출력
}
//<input functions>
void in_name()
{
    short tmp_num;
    do {
        print_movie(); //영화 순서, 목록 출력
        printf("몇 번째 영화를 예매 하시겠습니까?\n-> ");
        scanf("%hd",&tmp_num); //영화 순서 입력받기
    } while(0>=tmp_num || tmp_num >=count_movie+1); //입력 범위 벗어났을때만 반복
    num_movie = tmp_num-1; //인덱스는 0부터 시작이니 -1
}
void in_time()
{
    short tmp_num;
    do {
        print_time(); //시간대 출력
        printf("예매를 원하는 시간대 번호를 입력해 주세요.\n-> ");
        scanf("%hd",&tmp_num); //영화 시간 입력받기
    } while(0>=tmp_num || tmp_num >=count_time+1); //입력 범위 벗어났을때만 반복
    num_time = tmp_num-1; //인덱스는 0부터 시작이니 -1
}
void in_count()
{
    short tmp_num;
    do {
        printf("예매 권 수를 입력해 주세요.(최대 3매)\n-> ");
        scanf("%hd",&tmp_num);
        if(tmp_num > movie[num_movie].left_seat[num_time]) {
        //예매하려는 좌석 수가 남은 좌석수 보다 많을때
            tmp_num=0;
            printf("입력이 남은 좌석 수를 초과합니다!\n");
        }
    } while(0>=tmp_num || tmp_num>3); //입력 범위 벗어났을때만 반복
    num_book = tmp_num;
}
void in_seat()
{
    char tmp_str[10];
    short count_repeat=0;
    while(1)
    {
        screen_clear();
        print_seats(); //현재 예매 현황 출력
        if(count_repeat >= num_book) {
        //예매한 개수가 예매해야하는 좌석 수보다 많거나 같을때 끝낼지 바꿀지 입력
            char tmp_char;
            printf("해당 좌석으로 예매를 진행 하시겠습니까? (Y/N)\n: ");
            for(int i=0;i<num_book;i++)
                printf("%s ",table_book[i]);
            printf("\n-> ");
            scanf("%*c");
            scanf("%c",&tmp_char);
            if(tmp_char == 'Y' || tmp_char == 'y') { //Yes -> 결정 & 저장
                break;
            }
            else if(tmp_char == 'N' || tmp_char == 'n') { //No -> 취소 & 마지막 예매 취소
                count_repeat--;
                short x = table_book[count_repeat][0]-'A';
                short y = table_book[count_repeat][1]-'1';
                movie[num_movie].seat[num_time][x][y] = '0'; //마지막 입력 취소
                strcpy(table_book[count_repeat],"NULL"); //마지막 입력 취소
                continue;
            }
            else
                continue;
        }
        printf("0 : 빈 자리, H : 이미 예매된 자리, P : 현재 예매중인 자리\n");
        printf("예약할 좌석의 좌표를 입력해 주세 요. ex)A2\n");
        printf("입력 취소를 원한다면 Back 입력.\n->");
        scanf("%s",tmp_str);
        if(strcmp(tmp_str,BACK)==0 && count_repeat>0){
        //마지막 입력 취소
        //최소 하나는 입력 되어 있고 Back 입력됐을때.
            count_repeat--;
            short x = table_book[count_repeat][0]-'A';
            short y = table_book[count_repeat][1]-'1';
            movie[num_movie].seat[num_time][x][y] = '0';
            strcpy(table_book[count_repeat],"NULL");
        }
        else {
            if(strlen(tmp_str)>Max_Len) continue; //입력된 좌표가 허용된 범위를 넘었으면 다시 입력받기
            if((tmp_str[0]-'A') >= 0 && (tmp_str[0]-'A') < count_row) { //좌석 범위 안에 있는지 확인(행)
                if((tmp_str[1]-'1') >= 0 && (tmp_str[1]-'1') < count_col) { //좌석 범위 안에 있는지 확인(열)
                    short x = tmp_str[0]-'A';
                    short y = tmp_str[1]-'1';
                    //해당 좌석이 이미 예매된 좌석인지 확인
                    if(movie[num_movie].seat[num_time][x][y] == 'H' || movie[num_movie].seat[num_time][x][y] == 'P') {
                        printf("이미 예매된 자리 입니다. 다른 자리를 선택해 주세요.\n");
                        printf("Enter 키를 눌러 진행..");
                        scanf("%*c"); //버퍼에 있는 개행문자('\n') 없애기
                        getchar(); //Enter키를 누르면 진행되게 하기
                        continue;
                    }
                    movie[num_movie].seat[num_time][x][y] = 'P'; //정상적으로 예매가 가능하다면 해당 좌석을 'P'로 바꾸기
                    strcpy(table_book[count_repeat++],tmp_str); //배열에 입력된 좌표를 복사해두기
                }
            }
        }
    }
}
