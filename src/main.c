#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include "terminal.h"

int main(int argc, char **argv)
{
  if (argc != 2){
    printf("Invalid Input\n");
    printf("Usage: %s file.txt\n", argv[0]);
    return 1;
  }

  terminal(argv[1]);

  return 0;
}
