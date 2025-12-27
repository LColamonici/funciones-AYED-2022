#ifndef _TARRAYS_T_
#define _TARRAYS_T_

#include <iostream>

template <typename T>
int add(T arr[],int& len,T e)
{
   /*
    * Descripción: Agrega el elemento e al final de arr incrementando su longitud len.
    *
    * Retorna: int – Posición del array donde quedó ubicado el elemento que agregamos.
    */
   arr[len]=e;
   len++;
   return len-1;
}

template <typename T>
void insert(T arr[],int& len,T e,int p)
{
   /*
    * Descripción: Remueve el elemento ubicado en la posición p del array arr.
    * Desplaza ubicados a partir de p y decrementa la longitud len.
    *
    * Retorna: void.
    */
   for(int i=len-1;i>=p;i--)
   {
      arr[i+1]=arr[i];
   }
   arr[p]=e;
   len++;
}

template <typename T>
T remove(T arr[],int& len,int p)
{
   /*
    * Descripción: Remueve el elemento ubicado en la posición p del array arr.
    * Desplaza ubicados a partir de p y decrementa la longitud len.
    *
    * Retorna: T – Elemento que fue removido del array.
    */
   T ret = arr[p];

   for(int i=p+1;i<len;i++) arr[i-1]=arr[i];
   len--;

   return ret;
}

template <typename T, typename K>
int find(T arr[],int len,K k,int cmpTK(T,K))
{
   /*
    * Descripción: Retorna la posición de la primera ocurrencia de k dentro de arr o un valor negativo si arr no contiene a k.
    *
    * Retorna: int – Posición de la primera ocurrencia de k dentro de arr o un valor negativo si arr no contiene a k.
    */
   for(int i=0;i<len;i++)
   {
      if(cmpTK(arr[i], k)==0) return i;
   }
   return -1;
}

template <typename T>
int orderedInsert(T arr[],int& len,T e,int cmpTT(T,T))
{
   /*
    * Descripción: Inserta e dentro de arr según el criterio de precedencia que
    * establece cmpTT, y retorna la posición donde dicho elemento quedó insertado.
    * El array arr debe estar ordenado o vacío.
    *
    * Retorna: int – Posición donde quedó insertado e dentro de arr.
    */

   /*for(int i=0;i<len;i++)
   {
      if(cmpTT(arr[i], e)>0)//cuando los elementos empiezan a preceder a 'e' segun cmpTT
      {
         insert(arr, len, e, i); //inserto 'e' en la posicion 'i'
         return i;
      }
   }
   insert(arr, len, e, len); //si no hay elementos que
   return len-1;*/

   int i=0;
   while(i<len  &&  cmpTT(arr[i], e)<=0)
   {
      i++;
   }
   insert(arr, len, e, i);
   return i;
}

template <typename T>
void swapTT(T& a, T& b)
{
   T aux = a;
   a=b;
   b=aux;
}

template<typename T>
bool sortHeap(T arr[], int posF, int len, int cmpTT(T, T))
{
   bool ret=false;

   if(len > posF*2+1 && cmpTT(arr[posF] , arr[posF*2+1])<0)
   {
      swapTT(arr[posF], arr[posF*2+1]);
      ret=true;
   }

   if(len > posF*2+2 && cmpTT(arr[posF] , arr[posF*2+2])<0)
   {
      swapTT(arr[posF], arr[posF*2+2]);
      ret=true;
   }

   return ret;
}

template <typename T>
void sort(T arr[],int len,int cmpTT(T,T))
{
   /*
    * Descripción: Ordena arr según el criterio de precedencia que establece cmpTT.
    *
    * Retorna: void.
    */

   /*bool sorted=false;

   while(!sorted)
   {
      sorted=true;
      for(int i=0;i<len-1;i++)
      {
         if(cmpTT(arr[i], arr[i+1])>0) //si el valor en i+1 es menor al valor en i segun cmpTT
         {
            sorted=false;//veo que no esta ordenado y swappeo
            T aux = arr[i];
            arr[i]=arr[i+1];
            arr[i+1]=aux;
            //end of swappeo
         }
      }
   }
   return;*/

   while( len>0 )
   {
      bool heaped = false;
      while( !heaped )
      {
         heaped = true;
         int ultPadre = len/2-1;
         //primero convierto en heap la ultima terna padre-hijos
         for( int i = ultPadre; i>=0; i-- )
         {
            if( sortHeap(arr,i,len, cmpTT)==true ) //si se tiene que ordenar para hecer un heap, no esta "heapeado" xd
               heaped = false;
         }
      }
      swapTT(arr[0],arr[len-1]);
      len--;
   }
}



#endif
