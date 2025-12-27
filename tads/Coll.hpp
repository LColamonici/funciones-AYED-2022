#ifndef _TCOLL_T_
#define _TCOLL_T_

#include <iostream>
#include "../funciones/strings.hpp"
#include "../funciones/tokens.hpp"

using namespace std;

template <typename T>
struct Coll
{
   string s;
   char sep;
   int currentPos; //me sirve para el collNext y collHasNext
};

template <typename T>
Coll<T> coll(char sep)
{
   Coll<T> c;
   c.s = "";
   c.sep = sep;
   c.currentPos = 0;
   return c;
}

template <typename T>
Coll<T> coll()
{
   Coll<T> c;
   c.s = "";
   c.sep = '¬'; //separador por defecto (no creo que muchas colecciones lo vayan a tener)
   c.currentPos = 0;
   return c;
}

template <typename T>
int collSize(Coll<T> c)
{
   return tokenCount(c.s,c.sep);
}

template <typename T>
void collRemoveAll(Coll<T>& c)
{
   c.s = "";
}

template <typename T>
void collRemoveAt(Coll<T>& c, int p)
{
   removeTokenAt(c.s,c.sep,p); //cambiar esta funcion desde tokens.hpp
}

template <typename T>
int collAdd(Coll<T>& c, T t, string tToString(T))
{
   addToken(c.s,c.sep,tToString(t));
   return collSize(c)-1;
}

template <typename T>
void collSetAt(Coll<T>& c, T t, int p, string tToString(T))
{
   setTokenAt(c.s,c.sep,tToString(t),p);
}

template <typename T>
T collGetAt(Coll<T> c, int p, T tFromString(string))
{
   T t;

   t = tFromString(getTokenAt(c.s,c.sep,p));

   return t;
}

template <typename T, typename K>
int collFind(Coll<T> c, K k, int cmpTK(T, K), T tFromString(string))
{
   for( int i = 0; i<collSize(c)-1; i++ )
   {
      if( cmpTK(collGetAt(c,i,tFromString),k)==0 )
         return i;
   }
   return -1; //si el elemento no esta en la coleccion
}

template <typename T>
bool collHasNext(Coll<T> c)
{
   return c.currentPos < (collSize(c)-1)?true:false; //la posicion actual es menor a la ultima posible? devuelve true
}

template <typename T>
T collNext(Coll<T>& c, T tFromString(string))
{
   c.currentPos += 1;
   T t = collGetAt(c,c.currentPos,tFromString);
   return t;
}

template <typename T>
T collNext(Coll<T>& c, bool& endOfColl, T tFromString(string))
{
   c.currentPos += 1;
   T t = collGetAt(c,c.currentPos,tFromString);
   endOfColl = collHasNext(c)?false:true;
   return t;
}

template <typename T>
void collReset(Coll<T>& c)
{
   c.currentPos = 0;
}

template <typename T>
void collSort(Coll<T>& c, int cmpTT(T, T), T tFromString(string), string tToString(T))
{
   //voy a hacer un ordenamiento de burbujeo porq soy pt y no se otro
   bool sortDone = false;

   while( !sortDone )
   {
      T tCurrent = collGetAt(c,0,tFromString); //agarro el primer elemento
      collReset(c);
      sortDone = true; //verdadero hasta que vea que no lo es xd
      while( collHasNext(c) )
      {
         T tNext = collGetAt<T>(c,c.currentPos+1,tFromString); //lo mismo que el next, pero no quiero que vaya al siguiente todavia

         if( cmpTT(tCurrent,tNext)>0 ) //si el primero es mas grande que el segundo
         {
            sortDone = false;
            //swappeo los dos elementos
            collSetAt<T>(c, tNext, c.currentPos, tToString);
            collSetAt<T>(c, tCurrent, c.currentPos+1, tToString);
            //end of swappeo (?)
         }

         if( collHasNext(c) )
         {
            tCurrent = collNext<T>(c,tFromString); //setea el valor de Current para la proxima iteracion
         }
         else tCurrent = collGetAt(c, 0, tFromString);
      }
   }

}

#endif
