#ifndef _TFILES_T_
#define _TFILES_T_

#include <string.h>
#include <iostream>
#include <stdio.h>

template<typename T> void write(FILE* f, T& t)
{
   fseek(f,0,SEEK_CUR);

   fwrite(&t, sizeof(T), 1, f);
   // Se debe anteponer esta linea al inicio de la funcion.
   // De otro modo, apareceran errores al momento de actualizar
   // archivos. Esto se debe a un error en la implementacion de Windows.
   //
   // fseek(f,0,SEEK_CUR);
}

template<typename T> T read(FILE* f)
{
   fseek(f,0,SEEK_CUR);
   // Se debe anteponer esta linea al inicio de la funcion.
   // De otro modo, apareceran errores al momento de actualizar
   // archivos. Esto se debe a un error en la implementacion de Windows.
   //
   // fseek(f,0,SEEK_CUR);

   T t;
   fread(&t, sizeof(T), 1, f);
   return t;
}

template<typename T> void seek(FILE* f, int n)
{
   fseek(f, n*sizeof(T), SEEK_SET);
}

template<typename T> int filePos(FILE* f)
{
   return  ftell(f)/sizeof(T);
}

template<typename T> int fileSize(FILE* f)
{
   //return sizeof(f);
   int pos = filePos<T>(f);

   seek<T>(f, 0);
   int i=0;
   while(!feof(f))
   {
      read<T>(f);
      i++;
   }
   seek<T>(f, pos);
   return i-1;
}



#endif
