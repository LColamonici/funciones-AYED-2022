#ifndef _TARR_BITREADER_
#define _TARR_BITREADER_

#include "../funciones/files.hpp"
#include <iostream>
#include <stdio.h>
#include <string.h>
#include "../funciones/strings.hpp"



struct BitReader
{
   FILE* f;
   char curr;
   unsigned short int bitsLeftOnCurr;
};

BitReader bitReader(FILE*& f)
{
   BitReader br;
   br.curr='\0';
   br.f=f;
   br.bitsLeftOnCurr=0;
   return br;
}

void bitReaderStartNewByte(BitReader& br)
{
   br.curr = read<char>(br.f);
   br.bitsLeftOnCurr=8;
}

int bitReaderRead(BitReader& br)
{
   if(br.bitsLeftOnCurr==0)
   {
      bitReaderStartNewByte(br);
   }
   int ret = (br.curr & 128) / 128; //hace como un bitmask solo viendo el bit mas pesado //((br.curr << (br.bitsLeftOnCurr -1))+1) % 2 ;
   br.curr=br.curr<<1;
   br.bitsLeftOnCurr--;
   return ret;
}



#endif
