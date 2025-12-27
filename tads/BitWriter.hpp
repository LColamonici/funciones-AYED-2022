#ifndef _TARR_BITWRITER_
#define _TARR_BITWRITER_

#include "../funciones/files.hpp"
#include "../funciones/strings.hpp"
#include <iostream>
#include <stdio.h>
#include <string.h>
#include "../funciones/strings.hpp"


struct BitWriter
{
   FILE* f;
   string bits;
};

BitWriter bitWriter(FILE*& f)
{
   BitWriter bw;
   bw.f=f;
   bw.bits="";
   return bw;
}


void bitWriterFlush(BitWriter& bw)
{
   for(int i=0;i<length(bw.bits)%8;i++) bw.bits+='0'; // llena de ceros hasta tener una cant de bits multiplo de 8
   //bw.bits=rpad(bw.bits, 8, '0');

   unsigned char c;
   c=c<<8;
   for(int i=0;i<8;i++)
   {
      c=c<<1;
      unsigned int newBit=charToInt((char)bw.bits[i]); //puede ser 1 o 0
      c = c | newBit; //hago un "o" logico para sumar los bits
   }
   write<unsigned char>(bw.f, c);
}


void bitWriterWrite(BitWriter& bw, int bit)
{
   int b=bit;
   bw.bits+= (b==0?'0':'1') ;
   if( length(bw.bits)==8 )
   {
      bitWriterFlush(bw);
   }
}

void bitWriterWrite(BitWriter& bw, string s)
{
   for(int i=0;i<length(s);i++)
   {
      bw.bits+=s[i];
      if(length(bw.bits)==8)
      {
         bitWriterFlush(bw);
      }
   }
}



#endif
