#ifndef _TARR_TAD_
#define _TARR_TAD_

#include <iostream>
#include <stdlib.h>
#include "../funciones/arrays.hpp"

using namespace std;


template <typename T>
int redimensionar(T*& arr, int& cap)
{
   /*
    * Crea un nuevo array con el doble de capacidad y mueve ahi el contenido del array original
    *
    * Retorna: int - la nueva capacidad del array
    */
   cap*=2;
   T* nuevo = new T[cap];
   for(int i=0;i<cap;i++)
   {
      nuevo[i]=arr[i];
   }
   delete arr;
   arr=nuevo;
   return cap;
}


template<typename T>
struct Array
{
   T* arr ;
   int len;
   int cap;
};

template<typename T>
Array<T> array()
{
   /*
    * Descripción: Inicializa un array cuya capacidad inicial será establecida por defecto.
    * La longitud del array será 0, y se incrementará a medida que se agreguen o inserten nuevos elementos.
    *
    * Retorna: Array<T> – El array.
    */

   Array<T> ret;
   ret.cap=100;//cambiar
   ret.arr = new T[ret.cap];
   ret.len=0;
   return ret;
}

template<typename T>
int arrayAdd(Array<T>& a,T t)
{
   /*
    * Descripción: Agrega t al final de a incrementando, de ser necesario, su capacidad.
    * Retorna la posición del arr donde quedó ubicado el elemento t.
    *
    * Retorna: int – Posición de a donde se agregó el elemento t.
    */

   if(a.len>=a.cap)
   {
      redimensionar(a.arr, a.cap);
   }

   add(a.arr, a.len, t);
   return a.len-1;
}

template<typename T>
T* arrayGet(Array<T> a,int p)
{
   /*
    * Descripción: Retorna la dirección del elemento de a ubicado en la posición p.
    *
    * Retorna: T* – Dirección del elemento ubicado en la posición p del array a.
    */

   return a.arr+p;
}

template<typename T>
void arraySet(Array<T>& a,int p,T t)
{
   /*
    * Descripción: Asigna el elemento t en la posición p del array a.
    *
    * Retorna: void
    */

   *(a.arr+p)=t;
}

template<typename T>
void arrayInsert(Array<T>& a,T t,int p)
{
   /*
    * Descripción: Inserta t en la posición p del array a.
    *
    * Retorna: void.
    */

   if(a.len>=a.cap) redimensionar(a.arr, a.cap);
   insert(a.arr, a.len, t, p);
}

template<typename T>
int arraySize(Array<T> a)
{
   /*
    * devuelve la cantidad de elementos usandose en el array
    *
    * la verdad que se explica solo xd
    */
   return a.len;
}

template<typename T>
T arrayRemove(Array<T>& a,int p)
{
   /*
    * Descripción: Remove el elemento de a ubicado en la posición p.
    *
    * Retorna: T – Elemento que ocupaba la posición p dentro de a.
    */
   T t = *arrayGet(a, p);
   remove(a.arr, a.len, p);
   return t;
}

template<typename T>
void arrayRemoveAll(Array<T>& a)
{
   /*
    * limpia el array
    *
    * de vuelta, se autoexplica xd
    */
   a.len=0; //si estan por fuera de len, no existen (y cuando haga add o insert se sobreescriben)
}

template<typename T,typename K>
int arrayFind(Array<T> a,K k,int cmpTK(T,K))
{
   /*
    * Descripción: Retorna la posición que k ocupa dentro de a, según la
    * función de comparación cmpTK, o un valor negativo si a no contiene a k.
    *
    * Retorna: int – Posición de la primera ocurrencia de k dentro de a o un valor negativo si a no contiene a k.
    */

   for(int i=0;i<a.len;i++)
   {
      if(cmpTK(*(a.arr+i), k) == 0) return i;
   }
   return -1;
}

template<typename T>
int arrayOrderedInsert(Array<T>& a,T t,int cmpTT(T,T))
{
   /*
    *Descripción: Inserta t en a según el criterio de precedencia que establece cmpTT.
    *
    *Retorna: int – Posición donde quedó insertado t dentro de a.
    */

   int i=0;
   while(i<a.len && cmpTT(*(a.arr+i), t) <= 0)
   {
      i++;
   }
   arrayInsert(a, t, i);
   return i;
}

template<typename T>
void arraySort(Array<T>& a,int cmpTT(T,T))
{
   /*
    * Descripción: Ordena el array a según establece cmpTT.
    *
    * Retorna: void
    */
   sort(a.arr, a.len, cmpTT);
}

#endif
