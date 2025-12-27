#ifndef _TTOKENS_T_
#define _TTOKENS_T_

#include <iostream>
#include <stdio.h>
#include "strings.hpp"
using namespace std;

int tokenBgn(string s, char sep, int i) //token beginning (en que posicion de s empieza el token)
{
   int pos = 0;
   for( int j = 0; j<length(s); j++ )
   {
      if( pos==i )
         return j;

      if( s[j]==sep )
         pos++;
   }

   if( pos<i )
      return -1; //si llega aca, te mandaste alguna cagada

   return -69; //no se como podrias llegar aca, pero si no pongo esto me da error
}

int tokenEnd(string s, char sep, int i)
{
   /*string aux = substring(s, tokenBgn(s, sep, i));
    if(charCount(aux, sep) == 0)
    {
    return length(aux);
    }*/
   int a = tokenBgn(s,sep,i+1);
   if( a==-1 )
      return length(s);
   else return a;
}
/*
 Estas funciones la meti yo, me hacen mas facil sacar tokens del medio
 de un string
 */

int tokenCount(string s, char sep)
{
   if( s=="" )
      return 0;
   return charCount(s,sep)+1;
}

void addToken(string& s, char sep, string t)
{
   if(s=="")
   {
      s+=t;
      return;
   }
   s += (sep+t);
}

string getTokenAt(string s, char sep, int i)
{
   string ret;
   int pos = 0;
   for( int j = 0; j<length(s); j++ )
   {
      if( pos==i )
      {
         int fin = indexOf(s,sep,j);
         if( fin==-1 ) //si es el ultimo token, no encuentra otro separador y devuelve -1
            fin = length(s);
         return substring(s,j,fin);
      }

      if( s[j]==sep )
      {
         pos++;
      }
   }
   return "Error: el elemento no existe dentro de la coleccion";
}

void removeTokenAt(string& s, char sep, int i)
{
   if(i==0)
   {
      s=substring(s, indexOf(s, sep)+1);
      return;
   }
   if(i==charCount(s, sep))
   {
      s=substring(s, 0, indexOfN(s, sep, i));
      return;
   }

   string bgn=substring(s, 0, indexOfN(s, sep, i));
   string end=substring(s, indexOfN(s, sep, i+1));
   s=bgn+end;
}

void setTokenAt(string& s, char sep, string t, int i)
{
   int bgn = tokenBgn(s,sep,i),end = tokenEnd(s,sep,i);
   string aux1 = substring(s,0,bgn);
   string aux2 = substring(s,end);
   if( aux2=="" )
      s = aux1+t;
   else s = aux1+t+sep+aux2;
}

int findToken(string s, char sep, string t)
{
   int i = 0;
   while( i<tokenCount(s,sep) )
   {
      if( getTokenAt(s,sep,i)==t )
         return i;
      i++;
   }
   return -1; //si hay un error
}

#endif
