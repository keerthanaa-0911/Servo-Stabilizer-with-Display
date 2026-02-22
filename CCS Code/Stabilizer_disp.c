#include<16F886.h>
#device ADC = 10
#fuses HS, Protect
#use delay(clock=20000000)

#define LCD_RS_PIN PIN_C2
#define LCD_RW_PIN PIN_B6 //A3, A4, A5 Unused Pins
#define LCD_ENABLE_PIN PIN_C3
#define LCD_DATA4 PIN_C4
#define LCD_DATA5 PIN_C5
#define LCD_DATA6 PIN_C6
#define LCD_DATA7 PIN_C7

#include<lcd.c>

/* void beep()
{
   output_high(PIN_C3);
   delay_ms(3000);
   output_low(PIN_C3);
   delay_ms(3000);
}    */

int16 low_cutoff, high_cutoff;
unsigned int volt_set;
int regulation, ct_amps_set, switch_on_min, high_delay_sec, low_delay_sec, ct_delay_sec;
unsigned int32 high_dlytmr, low_dlytmr, ct_dlytmr, switch_on_timer;

void delay_minutes(int min)
{
   for(int i=0;i<min;i++)
      delay_ms(60000);
}

int16 analog_read(int channel)
{
   set_adc_channel(channel);
   int16 val = read_adc();
   return val; 
}

void menu()
{
   lcd_gotoxy(1,1);
   lcd_putc("\f1.OUTPUT VOLT");
   lcd_gotoxy(1,2);
   lcd_putc("ENTER SETUP?(Y/N)");
   delay_ms(2000);

   /// OUTPUT VOLT
   
   if(!input(PIN_C0))
   {
      do{
         printf(lcd_putc, "\fSET VALUE: %u V", volt_set);
         if(!input(PIN_C1))
         {
            if(volt_set>=240)
            {
               volt_set = 225;
            }
            else
            {
               volt_set++;
            }
         }
         else if(!input(PIN_B7))
         {
            if(volt_set<=225)
            {
               volt_set = 240;;
            }
            else
            {
               volt_set--;
            }
         }
         delay_ms(3000);
      }while(!input(PIN_C1) || !input(PIN_B7));
      if(!input(PIN_C0))
      {
         printf(lcd_putc, "\fVALUE SET: %u V", volt_set);
         delay_ms(2000);
      }
   }
   else if(!input(PIN_C1))
   {
      lcd_gotoxy(1,1);
      lcd_putc("\f2.REGULATION");
      lcd_gotoxy(1,2);
      lcd_putc("ENTER SETUP?");
      delay_ms(2000);
   }
   
   /// REGULATION
   
   if(!input(PIN_C0))
   {
      do{
         printf(lcd_putc, "\fSET VALUE: %u", regulation);
         if(!input(PIN_C1))
         {
            if(regulation>=5)
            {
               regulation = 2;
            }
            else
            {
               regulation++;
            }
         }
         else if(!input(PIN_B7))
         {
            if(regulation<=2)
            {
               regulation = 5;
            }
            else
            {
               regulation--;
            }
         }
         delay_ms(3000);
      }while(!input(PIN_C1) || !input(PIN_B7));
      if(!input(PIN_C0))
      {
         printf(lcd_putc, "\fVALUE SET: %u", regulation);
         delay_ms(2000);
      }
   }
   else if(!input(PIN_C1))
   {
      lcd_gotoxy(1,1);
      lcd_putc("\f3.CT AMPS");
      lcd_gotoxy(1,2);
      lcd_putc("ENTER SETUP?");
      delay_ms(2000);
   }
   
   /// CT AMPS
   
   if(!input(PIN_C0))
   {
      do{
         lcd_gotoxy(1,1);
         printf(lcd_putc, "\fSET VALUE: %u A", ct_amps_set);
         if(!input(PIN_C1))
         {
            if(ct_amps_set>=10)
            {
               ct_amps_set = 5;
            }
            else
            {
               ct_amps_set++;
            }
         }
         else if(!input(PIN_B7))
         {
            if(ct_amps_set<=5)
            {
               ct_amps_set = 10;
            }
            else
            {
               ct_amps_set--;
            }
         }
         delay_ms(3000);
      }while(!input(PIN_C1) || !input(PIN_B7));
      if(!input(PIN_C0))
      {
         printf(lcd_putc, "\fVALUE SET: %u", ct_amps_set);
         delay_ms(2000);
      }
   }
   else if(!input(PIN_C1))
   {
      lcd_gotoxy(1,1);
      lcd_putc("\f4.LOW CUTOFF");
      lcd_gotoxy(1,2);
      lcd_putc("ENTER SETUP?");
      delay_ms(2000);
   }
   
   ///LOW CUTOFF 
   
   if(!input(PIN_C0))
   {
      do{
         printf(lcd_putc, "\fSET VALUE: %ld V", low_cutoff);
         if(!input(PIN_C1))
         {
            if(low_cutoff>=200)
            {
               low_cutoff = 130;
            }
            else
            {
               low_cutoff++;
            }
         }
         else if(!input(PIN_B7))
         {
            if(low_cutoff<=130)
            {
               low_cutoff = 200;
            }
            else
            {
               low_cutoff--;
            }
         }
         delay_ms(3000);
      }while(!input(PIN_C1) || !input(PIN_B7));
      if(!input(PIN_C0))
      {
         printf(lcd_putc, "\fVALUE SET: %ld V", low_cutoff);
         delay_ms(2000);
      }
   }
   else if(!input(PIN_C1))
   {
      lcd_gotoxy(1,1);
      lcd_putc("\f5.HIGH CUTOFF");
      lcd_gotoxy(1,2);
      lcd_putc("ENTER SETUP?");
      delay_ms(2000);
   }
   
    ///HIGH CUTOFF 
   
   if(!input(PIN_C0))
   {
      do{
         printf(lcd_putc, "\fSET VALUE: %ld V", high_cutoff);
         if(!input(PIN_C1))
         {
            if(high_cutoff>=280)
            {
               high_cutoff = 250;
            }
            else
            {
               high_cutoff++;
            }
         }
         else if(!input(PIN_B7))
         {
            if(high_cutoff<=250)
            {
               high_cutoff = 280;
            }
            else
            {
               high_cutoff--;
            }
         }
         delay_ms(3000);
      }while(!input(PIN_C1) || !input(PIN_B7));
      if(!input(PIN_C0))
      {
         printf(lcd_putc, "\fVALUE SET: %ld V", high_cutoff);
         delay_ms(2000);
      }
   }
   else if(!input(PIN_C1))
   {
      lcd_gotoxy(1,1);
      lcd_putc("\f6.SWITCH ON TIMER");
      lcd_gotoxy(1,2);
      lcd_putc("ENTER SETUP?");
      delay_ms(2000);
   }
   
   /// SWITCH ON TIMER
   
   if(!input(PIN_C0))
   {
      do{
         printf(lcd_putc, "\fCURRENT VALUE: %u min", switch_on_min);
         if(!input(PIN_C1))
         {
            if(switch_on_min>=10)
            {
               switch_on_min = 3;
            }
            else
            {
               switch_on_min++;
            }
         }
         else if(!input(PIN_B7))
         {
            if(switch_on_min<=3)
            {
               switch_on_min = 10;
            }
            else
            {
               switch_on_min--;
            }
         }
         delay_ms(3000);
      }while(!input(PIN_C1) || !input(PIN_B7));
      if(!input(PIN_C0))
      {
         printf(lcd_putc, "\fVALUE SET: %u min", switch_on_min);
         delay_ms(2000);
      }
   }
   else if(!input(PIN_C1))
   {
      lcd_gotoxy(1,1);
      lcd_putc("\f7. HIGH DELAY TIMER");
      lcd_gotoxy(1,2);
      lcd_putc("ENTER SETUP?");
      delay_ms(2000);
   }
   
   ///  HIGH DELAY TIMER
   
   if(!input(PIN_C0))
   {
      do{
         printf(lcd_putc, "\fCURRENT VALUE: %u min", high_delay_sec);
         if(!input(PIN_C1))
         {
            if(high_delay_sec>=10)
            {
               high_delay_sec = 3;
            }
            else
            {
               high_delay_sec++;
            }
         }
         else if(!input(PIN_B7))
         {
            if(high_delay_sec<=3)
            {
               high_delay_sec = 10;
            }
            else
            {
               high_delay_sec--;
            }
         }
         high_dlytmr = high_delay_sec;
         delay_ms(3000);
      }while(!input(PIN_C1) || !input(PIN_B7));
      if(!input(PIN_C0))
      {
         printf(lcd_putc, "\fVALUE SET: %u min", high_delay_sec);
         delay_ms(2000);
      }
   }
   else if(!input(PIN_C1))
   {
      lcd_gotoxy(1,1);
      lcd_putc("\f8. LOW DELAY TIMER");
      lcd_gotoxy(1,2);
      lcd_putc("ENTER SETUP?");
      delay_ms(2000);
   }
   
   /// LOW DELAY TIMER
   
   if(!input(PIN_C0))
   {
      do{
         printf(lcd_putc, "\fCURRENT VALUE: %u min", low_delay_sec);
         if(!input(PIN_C1))
         {
            if(low_delay_sec>=10)
            {
               low_delay_sec = 3;
            }
            else
            {
               low_delay_sec++;
            }
         }
         else if(!input(PIN_B7))
         {
            if(low_delay_sec<=3)
            {
               low_delay_sec = 10;
            }
            else
            {
               low_delay_sec--;
            }
         }
         low_dlytmr = low_delay_sec * 1000;
         delay_ms(3000);
      }while(!input(PIN_C1) || !input(PIN_B7));
      if(!input(PIN_C0))
      {
         printf(lcd_putc, "\fVALUE SET: %u min", low_delay_sec);
         delay_ms(2000);
      }
   }
   else if(!input(PIN_C1))
   {
      lcd_gotoxy(1,1);
      lcd_putc("\f9. CT DELAY TIMER");
      lcd_gotoxy(1,2);
      lcd_putc("ENTER SETUP?");
      delay_ms(2000);
   }
   
   /// CT DELAY TIMER
   
   if(!input(PIN_C0))
   {
      do{
         printf(lcd_putc, "\fCURRENT VALUE: %u min", ct_delay_sec);
         if(!input(PIN_C1))
         {
            if(ct_delay_sec>=10)
            {
               ct_delay_sec = 3;
            }
            else
            {
               ct_delay_sec++;
            }
         }
         else if(!input(PIN_B7))
         {
            if(ct_delay_sec<=3)
            {
               ct_delay_sec = 10;
            }
            else
            {
               ct_delay_sec--;
            }
         }
         ct_dlytmr = ct_delay_sec * 1000;
         delay_ms(3000);
      }while(!input(PIN_C1) || !input(PIN_B7));
      if(!input(PIN_C0))
      {
         printf(lcd_putc, "\fVALUE SET: %u min", ct_delay_sec);
         delay_ms(2000);
      }
   }
   else if(!input(PIN_C1))
   {
      return;
   }
}


void main()
{
   int16 adc_in, adc_out, adc_ct;
   float value_in, value_out, value_ct, volt_in, volt_out, ct_amps;
   low_cutoff = 170; 
   high_cutoff = 260;
   volt_set = 225;
   regulation = 5;
   ct_amps_set = 10;
   switch_on_min = 3;
   high_delay_sec = 5;
   low_delay_sec = 5;
   ct_delay_sec = 3;
   /// switch_on_timer = switch_on_min * 60 * 1000;
   high_dlytmr = high_delay_sec * 1000;
   low_dlytmr = low_delay_sec * 1000; 
   ct_dlytmr = ct_delay_sec * 1000;
   
   setup_adc(ADC_CLOCK_INTERNAL);
   setup_adc_ports(sAN0 | sAN1 | sAN2);
   delay_us(20);
   lcd_init();
   delay_ms(50);
   lcd_putc("STARTING");
   
   while(1)
   {
      delay_ms(1000);
      delay_us(20);
      adc_in = analog_read(0);
      value_in = (adc_in*5)/1023.0;
      volt_in = value_in*230;
      
      delay_us(20);
      adc_out = analog_read(1);
      value_out = (adc_out*5)/1023.0;
      volt_out = value_out*230;
      
      /* delay_us(20);
      adc_ct = analog_read(2);
      value_ct = (adc_ct*5)/1023.0;
      ct_amps = value_ct*230;  */
      
      lcd_gotoxy(1,1);
      printf(lcd_putc, "\fVOLT IN: %.2f", volt_in);
      lcd_gotoxy(1,2);
      printf(lcd_putc, "VOLT OUT: %.2f", volt_out);
      
      
      //LOW OR HIGH CUTOFF
      
      if(volt_out<low_cutoff || volt_out>high_cutoff)
      {
         if(volt_out<low_cutoff)
         {
            delay_ms(low_dlytmr);
            adc_out = analog_read(1);
            volt_out = ((adc_out*5)/1023.0)*230;
            if(volt_out<low_cutoff)
            {
               output_low(PIN_B1);
               lcd_putc("\fLOW VOLTAGE");
               //beep();
            }
            else
            {
               output_high(PIN_B1);
            }
         }
         else if(volt_out>high_cutoff)
         {
            delay_ms(high_dlytmr);
            adc_out = analog_read(1);
            volt_out = ((adc_out*5)/1023.0)*230;
            if(volt_out>high_cutoff)
            {
               output_low(PIN_B1);
               lcd_putc("\fHIGH VOLTAGE");
               //beep();
            }
            else
            {
               output_high(PIN_B1);
            }
         }
      }
      else
      {
         output_high(PIN_B1);
      }
      
      // CT - CUTOFF
      
      /* if(ct_amps>ct_amps_set)
      {
         delay_ms(ct_dlytmr);
         if(ct_amps>ct_amps_set)
         {
            output_low(PIN_B1);
            lcd_putc("\fOVERLOAD");
            //beep();
         }
      }  */
      
      // LEFT-RIGHT MOVEMENT
      
      if(volt_out<=volt_set-regulation)
      {
         output_high(PIN_B0);   
      }
      else if(volt_out>volt_set+regulation)
      {
         output_high(PIN_B2);
      }
      else if(volt_out>volt_set-regulation && volt_out<=volt_set+regulation)
      {
         output_low(PIN_B0);
         output_low(PIN_B2);
      }
      
      if(!input(PIN_C0))
      {
         delay_ms(4500);
         if(!input(PIN_C0))
         {
            lcd_putc("\fENTER MENU? (Y/N)");
            delay_ms(2000);
            if(!input(PIN_C1))
            {
                lcd_putc("\fENTER MENU - YES?");
                delay_ms(2000);
                if(!input(PIN_C1))
                {
                  menu();
                }
            }
            lcd_putc("\fEXITING");
         }
      }
   }
}

