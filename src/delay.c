//delay.c
// Define a function and its parameter list.
void delay_us(unsigned int dly_us)
{
   // Perform the operation or assignment in this statement.
   dly_us*=12;
   // Repeat the following block while the condition remains true.
   while(dly_us--);
}
// Define a function and its parameter list.
void delay_ms(unsigned int dly_Ms)
{
	  // Perform the operation or assignment in this statement.
	  dly_Ms*=12000;
      // Repeat the following block while the condition remains true.
      while(dly_Ms--);
}
// Define a function and its parameter list.
void delay_s(unsigned int dly_s)
{
	  // Perform the operation or assignment in this statement.
	  dly_s*=12000000;
      // Repeat the following block while the condition remains true.
      while(dly_s--);
}
			  															                    
