#pragma once
#ifndef _LCD_H
#define _LCD_H

void WRComL(unsigned char _data);
void WRComR(unsigned char _data);
void WRDataL(unsigned char _data);
void WRDataR(unsigned char _data);
void DisplayL(unsigned char *pt, char count);
void DisplayR(unsigned char * pt, char count);
void SETXYL(unsigned char x, unsigned char y);
void SETXYR(unsigned char x, unsigned char y);

void LCD_INIT();
void DisLine2();
void DisLine1();
void DisLine3();
void DisLine4();
void DisOption(int i);
void DelayTime();
void DisNote(int i);

#endif
