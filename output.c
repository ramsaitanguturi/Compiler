#include <stdio.h>

int getFive(){
int t0;
t0 = 5;
return t0;
}

int main(){
int x,t1,a,t2,b,t3,i,t4,t5,t6,t7,t8,t9;

printf("%s\n", "Program Start");
scanf("%d", &x);
t1 = getFive();
a = t1;
t2 = a + x;
b = t2;
printf("%d\n", b);
t3 = 0;
i = t3;
L0:
t4 = 3;
t5 = i < t4;
if(!t5) goto L1;
t6 = 10;
t7 = b > t6;
if(!t7) goto L2;
printf("%s\n", "big");
goto L3;
L2:
printf("%s\n", "small");
L3:
printf("%d\n", i);
t8 = 1;
t9 = i + t8;
i = t9;
goto L0;
L1:
printf("%s\n", "Program End");

return 0;
}
