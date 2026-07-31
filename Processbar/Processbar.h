#pragma once 
#include<stdio.h>
#include<memory.h>
#include<unistd.h>
#define Rate 5.0*1024*1024
#define num 100
//void Processbar();
void Processbar2(double current,double total);
void Download(double total);
