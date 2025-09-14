#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <wait.h>

int sum_range(int, int);

int main(void) {
  int fd[2];
  const int BUF_SIZE = 16;
  char buffer[BUF_SIZE];
  pid_t pid;

  if(pipe(fd) < 0){
    perror("pipe error");
    exit(EXIT_FAILURE);
  }

  if((pid = fork()) < 0){
    perror("fork error");
  }
  
  if(pid > 0){
    // parent process
    int last;
    printf("[parent] This program will add up a range of numbers starting from 0 to N \n");
    printf("[parent] : Please enter the last number (N) in that range: ");
    scanf("%i", &last);
    // calculate data
    int mid = last/2;
    int a = sum_range(0, mid);
    printf("[parent] : the sum of numbers from %d to %d = %d\n", 0, mid, a);
    // send data to child
    sprintf(buffer, "%i-%i", mid+1, last);    
    int v = write(fd[1], buffer, BUF_SIZE);
    printf("[parent] : sent %s to child\n", buffer);
    int status = 0;
    // wait for chid process
    waitpid(pid, &status, WUNTRACED);  
    read(fd[0], buffer, BUF_SIZE);
    printf("[parent] : received %s from child\n", buffer);
    int b = atoi(buffer);
    printf("[parent] : the sum of numbers from %d to %d = %d\n", 0, last, a+b);
    close(fd[0]); // close read
    close(fd[1]); // close write
  }else{
    // child process
    // receive data
    read(fd[0], buffer, BUF_SIZE);
    printf("[child] : received %s from parent\n", buffer);
    // process data
    char* first = strtok(buffer, "-");
    char* last = strtok(NULL, "-");
    int f = atoi(first);
    int l = atoi(last);
    // calculate data
    int b = sum_range(f, l);
    // send date to parent
    sprintf(buffer, "%i", b);
    write(fd[1], buffer, BUF_SIZE);
    printf("[child] : the sum of numbers from %i to %i = %d\n", f, l, b);
    printf("[child] : sent %s to parent\n", buffer);
    close(fd[0]); // close read
    close(fd[1]); // close write
  }
  
  return 0;
}

int sum_range(int n, int m){
  int x = 0;
  for(int i = n; i <= m; i++) x += i;
  return x;
}

