#ifndef _TSTRINGS_T_
#define _TSTRINGS_T_

#include <iostream>
#include <stdio.h>
#include <math.h>
#include <string.h>
using namespace std;

int length(string s)
{
   int i = 0;
   while( (char)s[i]!=0 )
   {
      i++;
   }
   return i;
}

int charCount(string s, char c)
{
   int n = 0;
   for( int i = 0; i<length(s); i++ )
   {
      if( s[i]==c )
         n++;
   }
   return n;
}

string substring(string s, int d, int h)
{
   string ret = "";
   for( int i = d; i<h; i++ )
   {
      ret += s[i];
   }
   return ret;
}

string substring(string s, int d) // ok
{
   return substring(s,d,length(s));
}

int indexOf(string s, char c, int offSet) // ok
{
   for( int i = offSet; i<length(s); i++ )
   {
      if( (char)s[i]==c )
         return i;
   }
   return -1; //si el caracter no esta en ningun lado, devuelve -1 para indicar un error
}

int indexOf(string s, char c) // ok
{
   return indexOf(s,c,0);
}

int indexOf(string s, string toSearch, int offset) // ok
{
   if( length(s)<length(toSearch) )
   {
      return -1; //error
   }
   for( int i = offset; i<length(s); i++ )
   {
      if( substring(s,i,i+length(toSearch))==toSearch )
      {
         return i;
      }
   }
   return -1;
}

int indexOf(string s, string toSearch) // ok
{
   return indexOf(s,toSearch,0);
}

int lastIndexOf(string s, char c)
{
   int ret;
   for( int i = 0; i<length(s); i++ )
   {
      if( (char)s[i]==c )
      {
         ret = i;
      }
   }
   return ret;
}

int indexOfN(string s, char c, int n)
{
   int cont = 0;
   for( int i = 0; i<length(s); i++ )
   {
      if( (char)s[i]==c )
      {
         cont++;
      }
      if( cont==n )
         return i;
   }
   return -1; //si no se encontro la n-esima ocurrencia de c
}

int charToInt(char c)
{
   int ret = (int)c;
   if( ret>47&&ret<58 )
   {
      return ret-48;
   }
   if( ret>64&&ret<91 )
   {
      return ret-55;
   }
   if( ret>96&&ret<123 )
   {
      return ret-61;
   }
   return -1;
}

char intToChar(int i)
{
   if( 0<=i&&i<10 )
      return (char)(i+48);
   if( i<36 )
      return (char)(i+55);
   if( i<62 )
      return (char)(i+61);
   return '\0';
}

int getDigit(int n, int i)
{
   string s = "";
   while( n>0 )
   {
      s += intToChar(n%10);
      n /= 10;
   }
   if( i>=length(s) )
      return -1; //tira un error si la posicion no tiene un digito asignado
   return charToInt((char)s[i]);
}

int digitCount(int n)
{
   int i = 0;
   while( n>0 )
   {
      n /= 10;
      i++;
   }
   return i;
}

string intToString(int i)
{
   int aux = i;
   string s = "";

   while( aux>0 )
   {
      s = intToChar(aux%10)+s;
      aux /= 10;
   }

   return s;
}

int stringToInt(string s, int b) // ok
{
   int i = 1,base = 1,ret = 0,len = length(s);
   while( i<=len )
   {
      ret += charToInt((char)s[len-i])*base;
      base *= b;
      i++;
   }
   return ret;
}

int stringToInt(string s) // ok
{
   return stringToInt(s,10);
}

string charToString(char c)
{
   string s = "";
   return s+c;
}

char stringToChar(string s)
{
   return (char)s[0];
}

string stringToString(string s)
{
   return s;
}

string doubleToString(double d)
{
   /*int ent = (int)d;
   double dec = d-ent;
   string s = intToString(ent)+".";

   while( dec>0 )
   {
      dec *= 10;
      s += intToChar((int)dec);
      if( (int)dec>0 )
         dec -= (int)dec;
   }
   return s;*/
   char buffer[100];
   sprintf(buffer, "%f", d);
   string s=buffer;
   return s;
}

double stringToDouble(string s)
{
   /*string strEnt = substring(s,0,indexOf(s,'.'));
   string strDec = substring(s,indexOf(s,'.')+1);

   double ret = stringToInt(strEnt);
   double base = 10;

   for( int i = 0; i<length(strDec); i++ )
   {
      ret += (charToInt((char)strDec[i]))/base;
      base *= 10;
   }

   return ret;*/
   /*
   char buffer[50];
   //buffer=s;
   double d;
   d=sscanf(buffer, "%lf", d);*/
   return stod(s);
}

bool isEmpty(string s)
{
   return s=="";
}

bool startsWith(string s, string x)
{
   if( substring(s,0,length(x))==x )
   {
      return true;
   }
   return false;
}

bool endsWith(string s, string x)
{
   if( substring(s,length(s)-length(x))==x )
   {
      return true;
   }
   return false;
}

bool contains(string s, char c)
{
   for( int i = 0; i<length(s); i++ )
   {
      if( s[i]==c )
         return true;
   }
   return false;
}

string replace(string s, char oldChar, char newChar)
{
   for( int i = 0; i<length(s); i++ )
   {
      if( s[i]==oldChar )
      {
         s[i] = newChar;
      }
   }
   return s;
}

string insertAt(string s, int pos, char c)
{
   string ret = substring(s,0,pos);
   ret += c;
   ret += substring(s,pos);
   return ret;
}

string removeAt(string s, int pos)
{
   return substring(s,0,pos)+substring(s,pos+1);
}

string ltrim(string s)
{
   while( s[0]==' ' )
   {
      s = removeAt(s,0);
   }
   return s;
}

string rtrim(string s)
{
   while( s[length(s)-1]==' ' )
   {
      s = removeAt(s,length(s)-1);
   }
   return s;
}

string trim(string s)
{
   return ltrim(rtrim(s));
}

string replicate(char c, int n)
{
   string s = "";
   for( int i = 0; i<n; i++ )
   {
      s += c;
   }
   return s;
}

string spaces(int n)
{
   return replicate(' ',n);
}

string lpad(string s, int n, char c)
{
   string pad = replicate(c,n-length(s));
   return pad+s;
}

string rpad(string s, int n, char c)
{
   string pad = replicate(c,n-length(s));
   return s+pad;
}

string cpad(string s, int n, char c)
{
   string beg = "",end = "";
   for( int i = 0; i<n-length(s); i++ )
   {
      if( i%2==0 )
         beg += c;

      else end += c;
   }

   return beg+s+end;
}

bool isDigit(char c)
{
   if( charToInt(c)>=0&&charToInt(c)<10 )
      return true;

   else return false;
}

bool isLetter(char c)
{
   if( charToInt(c)>9&&charToInt(c)<62 )
      return true;

   else return false;
}

bool isUpperCase(char c)
{
   return charToInt(c)>9&&charToInt(c)<36;
}

bool isLowerCase(char c)
{
   return charToInt(c)>35&&charToInt(c)<62;
}

char toUpperCase(char c)
{
   if( isLowerCase(c) )
      return intToChar(charToInt(c)-26);

   return c;
}

char toLowerCase(char c)
{
   if( isUpperCase(c) )
      return intToChar(charToInt(c)+26);

   return c;
}

string toUpperCase(string s)
{
   for( int i = 0; i<length(s); i++ )
   {
      s[i] = toUpperCase((char)s[i]);
   }
   return s;
}

string toLowerCase(string s)
{
   for( int i = 0; i<length(s); i++ )
   {
      s[i] = toLowerCase((char)s[i]);
   }
   return s;
}

int cmpString(string a, string b) //calcula el que viene ultimo
{
   //a = toLowerCase(a);
   //b = toLowerCase(b);

   for( int i = 0; i<length(a); i++ )
   {
      if( charToInt((char)a[i])<charToInt((char)b[i]) || b[i] == '\0' )
         return -1;//cmpString("a", "z") = -1

      if( charToInt((char)a[i])>charToInt((char)b[i]) || b[i] == '\0')
         return 1;//cmpString("z", "a") = 1
   }
   //si llega a este punto, los strings hasta la longitud de A son iguales
   if( length(b)>length(a) ) //si b es mas largo que a, b es alfabeticamente mayor
      return -1;
   return 0;
}

int cmpDouble(double a, double b)
{
   if( a>b )
      return 1;
   if( a<b )
      return -1;
   return 0;
}

#endif
