/*
 * Copyright (c) 2021, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "ti_msp_dl_config.h"

#define LED_TOGGLE_DELAY 0.5
#define LED_TOGGLE_CYC (CPUCLK_FREQ * LED_TOGGLE_DELAY)

#define MAX_LUT_LEN 32
float row_lut[4][MAX_LUT_LEN];
float col_lut[4][MAX_LUT_LEN];
int   row_lut_len[4];
int   col_lut_len[4];
static int x[6000];
static uint8_t key_state [4][4] = {0};

int arr_row[] = {697, 770, 852, 941};
int arr_col[] ={1209, 1336, 1477, 1633};
/*
    TASK-1
        - Write a program to toggle the LED once
*/
//function to calculate the precomputed value for one time period
int fs = 13000;
void compute_lut(int f, int fs, float *arr_f, int *len_out) {
    int n = (int)ceil((float)fs / (float)f);   // samples per period
    if (n > MAX_LUT_LEN) n = MAX_LUT_LEN;
    for (int i = 0; i < n; i++) {
        arr_f[i] = sinf((2.0f * 3.14159265f * i * f) / fs);
    }
    *len_out = n;
}

void init_lut(void) {
    for (int j = 0; j < 4; j++)
        compute_lut(arr_row[j], fs, row_lut[j], &row_lut_len[j]);
    for (int j = 0; j < 4; j++)
        compute_lut(arr_col[j], fs, col_lut[j], &col_lut_len[j]);
}


void toggle_led(void) {
    DL_GPIO_togglePins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN );
}

int f1=0;
int f2=0;
void get_key(void) {
 DL_GPIO_setPins(KEYPAD_PORT, KEYPAD_ROW1_PIN);
 delay_cycles(10);
 if(DL_GPIO_readPins(KEYPAD_PORT,KEYPAD_COL1_PIN)){
    key_state[0][0] = 1;
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
    f1 = arr_row[0];
    f2 = arr_col[0];
 }
  if(DL_GPIO_readPins(KEYPAD_1_PORT,KEYPAD_1_COL2_PIN )){
    key_state[0][1] = 1;
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
    f1 = arr_row[0];
    f2 = arr_col[1];
  }
 if(DL_GPIO_readPins(KEYPAD_PORT,KEYPAD_COL3_PIN )){
    key_state[0][2] = 1;
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
    f1 = arr_row[0];
    f2 = arr_col[2];
 }
 if(DL_GPIO_readPins(KEYPAD_1_PORT,KEYPAD_1_COL4_PIN )){
    key_state[0][3] = 1;
    f1 = arr_row[0];
    f2 = arr_col[3];
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
 }
 DL_GPIO_clearPins(KEYPAD_PORT, KEYPAD_ROW1_PIN);
 
DL_GPIO_setPins(KEYPAD_PORT, KEYPAD_ROW2_PIN);
 delay_cycles(10);
 if(DL_GPIO_readPins(KEYPAD_PORT,KEYPAD_COL1_PIN )){
    key_state[1][0] = 1;
    f1 = arr_row[1];
    f2 = arr_col[0];
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
 }
  if(DL_GPIO_readPins(KEYPAD_1_PORT,KEYPAD_1_COL2_PIN )){
    key_state[1][1] = 1;
    f1 = arr_row[1];
    f2 = arr_col[1];
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
  }
 if(DL_GPIO_readPins(KEYPAD_PORT,KEYPAD_COL3_PIN )){
    key_state[1][2] = 1;
    f1 = arr_row[1];
    f2 = arr_col[2];
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
 }
 if(DL_GPIO_readPins(KEYPAD_1_PORT,KEYPAD_1_COL4_PIN )){
    key_state[1][3] = 1;
    f1 = arr_row[1];
    f2 = arr_col[3];
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
 }
 DL_GPIO_clearPins(KEYPAD_PORT, KEYPAD_ROW2_PIN);
 DL_GPIO_setPins(KEYPAD_PORT, KEYPAD_ROW3_PIN);
 delay_cycles(10);
 if(DL_GPIO_readPins(KEYPAD_PORT,KEYPAD_COL1_PIN )){
    key_state[2][0] = 1;
    f1 = arr_row[2];
    f2 = arr_col[0];
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
 }
  if(DL_GPIO_readPins(KEYPAD_1_PORT,KEYPAD_1_COL2_PIN )){
    key_state[2][1] = 1;
    f1 = arr_row[2];
    f2 = arr_col[1];

    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
  }
 if(DL_GPIO_readPins(KEYPAD_PORT,KEYPAD_COL3_PIN )){
    key_state[2][2] = 1;
    f1 = arr_row[2];
    f2 = arr_col[2];
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
 }
 if(DL_GPIO_readPins(KEYPAD_1_PORT,KEYPAD_1_COL4_PIN )){
    key_state[2][3] = 1;
    f1 = arr_row[2];
    f2 = arr_col[3];
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
 }
 DL_GPIO_clearPins(KEYPAD_PORT, KEYPAD_ROW3_PIN);
 DL_GPIO_setPins(KEYPAD_PORT, KEYPAD_ROW4_PIN);
 delay_cycles(10);
 if(DL_GPIO_readPins(KEYPAD_PORT,KEYPAD_COL1_PIN )){
    key_state[3][0] = 1;
    f1 = arr_row[3];
    f2 = arr_col[0];
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
 }
  if(DL_GPIO_readPins(KEYPAD_1_PORT,KEYPAD_1_COL2_PIN )){
    key_state[3][1] = 1;
    f1 = arr_row[3];
    f2 = arr_col[1];
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
  }
 if(DL_GPIO_readPins(KEYPAD_PORT,KEYPAD_COL3_PIN )){
    key_state[3][2] = 1;
    f1 = arr_row[3];
    f2 = arr_col[2];
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
 }
 if(DL_GPIO_readPins(KEYPAD_1_PORT,KEYPAD_1_COL4_PIN )){
    key_state[3][3] = 1;
    f1 = arr_row[3];
    f2 = arr_col[3];
    DL_GPIO_setPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
 }
 DL_GPIO_clearPins(KEYPAD_PORT, KEYPAD_ROW4_PIN);

}
//function to fetch the corresponding sin and cos values


void generate_dtmf_tone(int f1,int f2) {
   // int rIdx = -1;
   // for(int i = 0;i<4;i++){
   //    if(arr_row[i]==f1)
   //       rIdx = i;
   // }
   // int cIdx = -1;
   // for(int i = 0;i<4;i++){
   //    if(arr_col[i]==f2)
   //       cIdx = i;
   // }
   
   for(int n = 0; n < 6000;n++){
      // float s1 = row_lut[rIdx][n % row_lut_len[rIdx]];
      // float s2 = col_lut[cIdx][n % col_lut_len[cIdx]];
      float s =
            sinf((2.0f*3.14159265f*f1*n)/fs)
          + sinf((2.0f*3.14159265f*f2*n)/fs);
      // float sum = s1 + s2;
      x[n] = (s >= 0) ? 1 : 0;
   }
}

void play_tone() {
   for(int k = 0;k<6000;k++){
      if (x[k])
         DL_GPIO_setPins(KEYPAD_PORT, KEYPAD_SPEAKER_OUT_PIN);
      else
         DL_GPIO_clearPins(KEYPAD_PORT, KEYPAD_SPEAKER_OUT_PIN);
      delay_cycles(CPUCLK_FREQ/fs);
   }
}





int main(void)
{
    SYSCFG_DL_init();
    init_lut();
    while (1) {
        // ----- TASK-1 ------
        // toggle_led(); 
        // delay_cycles(160000000);
        
        get_key();
      //   delay_cycles(50);
        int key_pressed = 0;
        for(int i = 0;i<4 && !key_pressed; i++){
            for(int j = 0;j<4;j++){
                if(key_state[i][j]){
                    key_pressed = 1;
                    break;
                }
            }
        }
        if (key_pressed) {
            generate_dtmf_tone(f1,f2); //generate the entire sequence at once
            play_tone();
               
            }
            // no key pressed -> silence
            DL_GPIO_clearPins(KEYPAD_PORT, KEYPAD_SPEAKER_OUT_PIN);
            f1 = 0;
            f2 = 0;
            //reset later
            memset(key_state, 0, sizeof(key_state));
            DL_GPIO_clearPins(USER_LEDS_PORT, USER_LEDS_RED_LED_PIN);
        } 

         
        

    }

