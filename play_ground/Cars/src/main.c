#include <usart.h>
#include <avr/io.h>

typedef struct{
char make [20];
char model [12];
int year;
}CAR;


int main(){
  initUSART;
  CAR myCar  = { "VW", "Kever", 1968};

  printf("My old car\n");
  printf("Make : %s\n", myCar.make);
  printf("Model: %s\n", myCar.model);
  printf("Model: %d\n", myCar.year);
  printf("Memory size of CAR: %d\n", sizeof(CAR));
  return 0;
}