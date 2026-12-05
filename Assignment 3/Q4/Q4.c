// programmer:Muhammad Qasim Khan
// class:BDS-1A
// Roll.no:26k2529
//===FIRST HALF===
/*in the first half I started with the outer loop with one inner loop to make leading spaces folowed by the 
the * at the end to make the slope */
/*Then i had to make the exact mirror image on the other side so i had to print empty holow spaces*/
/*The formula for hollow spaces is (2xspacesxrow-num)-1 since i left 2 spaces in leading spaces the 
equation became (4x2xrow-num)-1*/
//===SECOND HALF===
/*the second half logic begins with printing out the decreasing empty spaces followed by the * print at the 
end*/
/*The hollow logic of the second half stems from the widest row of the second half which is N-1 row 
so put i=N-1 in the hollow formula hollow=4x(N-1)-1 which equals to 4N-5*/
/*since in the second half the spaces only shrink by one space therefore hollow=4xN-7(-2 for both sides)*/
/*separate the last row condition by a if-else statement*/
#include <stdio.h>
int main()

{
    int N;
    // 1-checking validity of the input
    printf("Enter the value of N");
    scanf("%d", &N);
    while (N % 2 == 0 || N<0)
    {
        printf("INVALID INPUT:Enter the value of N");
        scanf("%d", &N);
    }
    //printing first half
    for (int i = 0; i < N; i++)
    {
        // print the leading spaces
        for (int j = 0; j < N - i - 1; j++)
        {
            printf("  ");
        }
        printf("*");
        //print hollow spaces
        for (int k = 1; k <=(4*i)-1; k++)
        {
            printf(" ");
        }
       if(i>0) // condition to make the top tip
            printf("*");

        printf("\n");
    }
    //printing second half
     int hollow=4*N-7;
    for(int i=0;i<N-1;i++)
    {
        //printing leading spaces
        for(int k=0;k<=i;k++)
        {
            printf(" ");
        }
        //for the last row 
          if (i == N - 2)
    {
        // Bottom row: N stars
        for (int l = 0; l < N; l++)
            printf("* ");
    }
    else
    {
printf("*");
 //print decreasing hollow spaces
        for(int j=0;j<hollow;j++)
        {
            printf(" ");
        }
        printf("*");
        hollow-=2;//shrink gap by 2 for the next row
    } 
       printf("\n");
    }
    return 0;
}