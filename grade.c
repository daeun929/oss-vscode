#include <stdio.h>
#include <string.h>

#define MAX 30

int main() {
    char name[MAX][20]; 
    int score[MAX]; 
    char grade[MAX]; 
    int n = 0;
    int i, j;

    FILE *fp = fopen("students.txt", "r");
    if (fp == NULL) {
        printf("File open error!\n");
        return 1;
    }

    while (n < MAX && fscanf(fp, "%19s %d", name[n], &score[n]) == 2) {
        n++;
    }
    fclose(fp);

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (score[j] < score[j + 1]) {
                int tmp = score[j];
                score[j] = score[j + 1];
                score[j + 1] = tmp;

                char tname[20];
                strcpy(tname, name[j]);
                strcpy(name[j], name[j + 1]);
                strcpy(name[j + 1], tname);
            }
        }
    }

    int a_cnt = n * 30 / 100;
    int b_cnt = n * 70 / 100;
    for (i = 0; i < n; i++) {
        if (i < a_cnt)
            grade[i] = 'A';
        else if (i < b_cnt)
            grade[i] = 'B';
        else
            grade[i] = 'C';
    }

    printf("Name\tScore\tGrade\n");
    for (i = 0; i < n; i++) {
        printf("%s\t%d\t%c\n", name[i], score[i], grade[i]);
    }

    return 0;
}