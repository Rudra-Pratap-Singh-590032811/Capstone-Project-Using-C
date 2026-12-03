#include "project.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
static void getLine(char *out,size_t n){if(!fgets(out,(int)n,stdin)){puts("Input closed.");exit(0);}size_t k=strlen(out);if(k&&out[k-1]=='\n')out[k-1]=0;else {int c;while((c=getchar())!='\n'&&c!=EOF);}}
int readInt(const char *msg,int low,int high){char s[128],*end;long v;for(;;){printf("%s",msg);getLine(s,sizeof s);v=strtol(s,&end,10);while(isspace((unsigned char)*end))end++;if(end!=s&&!*end&&v>=low&&v<=high)return (int)v;printf("Enter a whole number from %d to %d.\n",low,high);}}
double readFare(const char *msg){char s[128],*end;double v;for(;;){printf("%s",msg);getLine(s,sizeof s);v=strtod(s,&end);while(isspace((unsigned char)*end))end++;if(end!=s&&!*end&&v>=1&&v<=1000000)return v;puts("Enter a valid fare between 1 and 1000000.");}}
void readText(const char *msg,char *out,size_t n){for(;;){printf("%s",msg);getLine(out,n);size_t i=0;while(isspace((unsigned char)out[i]))i++;if(out[i]&&strchr(out,'|')==NULL)return;puts("Required field cannot be empty or contain '|'.");}}
int dateValid(const char *s){int y,m,d;if(strlen(s)!=10||s[4]!='-'||s[7]!='-'||sscanf(s,"%4d-%2d-%2d",&y,&m,&d)!=3)return 0;for(int i=0;i<10;i++)if(i!=4&&i!=7&&!isdigit((unsigned char)s[i]))return 0;int md[]={0,31,28,31,30,31,30,31,31,30,31,30,31};if(y<2020||y>2100||m<1||m>12)return 0;if(m==2&&(y%400==0||(y%4==0&&y%100!=0)))md[2]=29;return d>=1&&d<=md[m];}
int timeValid(const char *s){int h,m;if(strlen(s)!=5||s[2]!=':'||sscanf(s,"%2d:%2d",&h,&m)!=2)return 0;for(int i=0;i<5;i++)if(i!=2&&!isdigit((unsigned char)s[i]))return 0;return h>=0&&h<=23&&m>=0&&m<=59;}
int same(const char *a,const char *b){while(*a&&*b){if(tolower((unsigned char)*a++)!=tolower((unsigned char)*b++))return 0;}return !*a&&!*b;}
void line(void){puts("--------------------------------------------------------------");}
