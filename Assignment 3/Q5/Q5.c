// programmer:Muhammad Qasim Khan
// class:BDS-1A
// Roll.no:26k2529
#include <stdio.h>
int main()
{
    int N;
    printf("Enter the value of N");
    scanf("%d", &N);
    while (N % 2 == 0)
    {
        printf("INVALID INPUT:Enter the value of N");
        scanf("%d", &N);
    }
    // upper part of the star
    //  outer loop navigates the tows
    for (int i = 0; i < N - 1; i++)
    {
        // print leading spaces
        for (int j = 0; j <= ((2 * N) - i) - 1; j++)
        {
            printf(" ");
        }
        printf("*");
        // print holow spaces
        for (int k = 0; k <= (2 * i) - 1; k++)
        {
            printf(" ");
        }
        // prevent the printing on on first row
        if (i > 0)
        {
            printf("*");
        }
        printf("\n");
    }
    // spaces to bring the middile line a bit closer
    printf("  ");
    // Middile part of the star
    for (int l = 0; l < N; l++)
    {
        printf("*");
    }
    // hollow spaces for the mid part
    // since it is the Nth row i used and adjusted the -2 acording to the spacing i needed
    for (int i = 0; i < (2 * N) - 2; i++)
    {
        printf(" ");
    }
    // the follow up on the other side
    for (int l = 0; l < N; l++)
    {
        printf("*");
    }
    printf("\n");
    
    //  Waist section: slants inward from both sides for (N - 1) rows
    for (int i = 0; i < N - 1; i++)
    {
        // 2 spaces to keep alignment with the middle line
        printf("  ");
        // loop for leading space 
        for (int j = 0; j <= i; j++)
        {
            printf(" ");
        }
        printf("*");
        // hollow spaces accounting for both N-star wings + center gap, shrinking by 2 each row
        for (int k = 0; k < (4 * N) - 6 - (2 * i); k++)//my original formula fo this was 2*(N-i-1) which equaled to 2N-3-2i since 2N-3 was small because i did not consider the width from the left N wing and the right N wing so 4N-2 i subtracted -4 for one step in from left and right and minus -2 for the charachter print  which resulted in 4N-6-2i        
        {
            printf(" ");
        }
        printf("*");
        printf("\n");
    }

    // Point of turn: 1 connecting row with 3 stars so the center V-notch meets cleanly
    // leading spaces to align the left outer edge directly below the waist
       // Point of turn: 1 connecting row with ** in the center so both sides stay symmetric
       //leading spaces followed by the print
    for (int j = 0; j < N + 2; j++)
    {
        printf(" ");
    }
    printf("*");
    // hollow spaces inside the left leg before the center vertex
    for (int k = 0; k < N - 3; k++)
    {
        printf(" ");
    }
    // two center stars (**) to match the even symmetry of your upper star
    printf("**");
    // hollow spaces inside the right leg mirroring the left leg
    for (int k = 0; k < N - 3; k++)
    {
        printf(" ");
    }
    printf("*\n");

    // Bottom two pointed legs: runs for (N - 2) rows below the point of turn
    for (int i = 0; i < N - 2; i++)
    {
        // left outer leading spaces (slants outward to the left by 1 space each row)
        for (int j = 0; j < N + 1 - i; j++)
        {
            printf(" ");
        }
        printf("*");

        // left leg hollow space (shrinks by 1 space each row down to 0)
        for (int k = 0; k < N - 3 - i; k++)
        {
            printf(" ");
        }
        printf("*");

        // center V-notch between the two legs 
        for (int m = 0; m < (4 * i) + 2; m++)
        {
            printf(" ");
        }
        printf("*");

        // right leg hollow space (mirrors left leg)
        for (int k = 0; k < N - 3 - i; k++)
        {
            printf(" ");
        }
        printf("*");
        printf("\n");
    }
}