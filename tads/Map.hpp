#ifndef _TMAP_TAD_
#define _TMAP_TAD_

#include <iostream>
#include "Array.hpp"

using namespace std;

template<typename K,typename V>
struct Map
{
   Array<K> keys;
   Array<V> values;
   int currentPos;
};

template<typename K,typename V>
Map<K,V> map()
{
   Map<K,V> m;
   m.keys = array<K>();
   m.values = array<V>();
   return m;
}

template<typename K,typename V>
V* mapGet(Map<K,V> m,K k)
{
   for(int i=0;i<m.keys.len;i++)
   {
      if(*(m.keys.arr+i)==k) return m.values.arr+i;
   }
   return NULL;
}

template<typename K,typename V>
V* mapPut(Map<K,V>& m,K k,V v)
{
   V* pnt = mapGet(m, k);
   if(pnt==NULL)
   {
      arrayAdd(m.keys, k);
      return m.values.arr + arrayAdd(m.values, v);
   }
   *pnt=v;
   return pnt;
}

template<typename K,typename V>
bool mapContains(Map<K,V> m,K k)
{
   return mapGet(m, k)!=NULL;
}

template<typename K,typename V>
V mapRemove(Map<K,V>& m,K k)
{
   V v = *mapGet(m, k);
   //int pos = (int)mapGet(m, k) - (int)m.keys.arr;
   int pos = arrayGet(m.keys, k) - m.keys.arr;
   arrayRemove(m.keys, pos);
   arrayRemove(m.values, pos);
   return v;
}

template<typename K,typename V>
void mapRemoveAll(Map<K,V>& m)
{
   arrayRemoveAll(m.values);
   arrayRemoveAll(m.keys);
}

template<typename K,typename V>
int mapSize(Map<K,V> m)
{
   return arraySize(m.keys);
}

template<typename K,typename V>
bool mapHasNext(Map<K,V> m)
{
   return !(m.currentPos>=m.keys.len);
}

template<typename K,typename V>
K mapNextKey(Map<K,V>& m)
{
   m.currentPos++;
   K k = *arrayGet(m.keys, m.currentPos);
   return k;
}

template<typename K,typename V>
V* mapNextValue(Map<K,V>& m)
{
   m.curentPos++;
   V* v = arrayGet(m.values, m.currentPos);
   return v;
}

template<typename K,typename V>
void mapReset(Map<K,V>& m)
{
   m.currentPos=0;
}

template<typename K,typename V>
void mapSortByKeys(Map<K,V>& m,int cmpKK(K,K))
{
   bool sorted=false;
   while(!sorted)
   {
      sorted=true;
      for(int i=0;i<mapSize(m)-1;i++)
      {
         if(cmpKK(m.keys.arr[i], m.keys.arr[i+1]) > 0)
         {
            K kAux = *arrayGet(m.keys, i);
            V vAux = *arrayGet(m.values, i);
            arraySet(m.keys, i, *arrayGet(m.keys, i+1));
            arraySet(m.values, i, *arrayGet(m.values, i+1));
            arraySet(m.keys, i+1, kAux);
            arraySet(m.values, i+1, vAux);
            sorted=false;
         }
      }
   }
}

template<typename K,typename V>
void mapSortByValues(Map<K, V>& m, int cmpVV(V, V))
{
   bool sorted = false;
   while( !sorted )
   {
      sorted = true;
      for( int i = 0; i<mapSize(m)-1; i++ )
      {
         if( cmpVV(m.values.arr[i],m.values.arr[i+1])>0 )
         {
            K kAux = *arrayGet(m.keys, i);
            V vAux = *arrayGet(m.values, i);
            arraySet(m.keys, i, *arrayGet(m.keys, i+1));
            arraySet(m.values, i, *arrayGet(m.values, i+1));
            arraySet(m.keys, i+1, kAux);
            arraySet(m.values, i+1, vAux);

            sorted = false;
         }
      }
   }
}

#endif

/*
#ifndef _TMAP_TAD_
#define _TMAP_TAD_

#include <iostream>
#include "Array.hpp"

using namespace std;

template <typename K, typename V>
struct Entry
{
   K key;
   V val;
};

template <typename K, typename V>
Entry<K, V> entry(K k, V v)
{
   Entry<K, V> en;
   en.key=k;
   en.val=v;
   return en;
}

template<typename K,typename V>
struct Map
{
   Array<Entry<K, V>> entries;
   int currentPos;
};

template<typename K,typename V>
Map<K,V> map()
{
   Map<K,V> m;
   m.entries=array<Entry<K, V>>();
   m.currentPos=0;
   return m;
}

template<typename K,typename V>
V* mapGet(Map<K,V> m,K k)
{
   for(int i=0;i<arraySize(m.entries);i++)
   {
      if(m.entries.arr[i].key == k) return &(m.entries.arr[i].val);
   }
   return NULL;
}

template<typename K,typename V>
V* mapPut(Map<K,V>& m,K k,V v)
{
   V* pnt = mapGet(m, k);
   if(pnt==NULL)
   {
      //arrayAdd()
   }
   return pnt;
}

template<typename K,typename V>
bool mapContains(Map<K,V> m,K k)
{
   return mapGet(m, k)!=NULL;
}

template<typename K,typename V>
V mapRemove(Map<K,V>& m,K k)
{
   V v = mapGet(m, k);
   return v;
}

template<typename K,typename V>
void mapRemoveAll(Map<K,V>& m)
{
}

template<typename K,typename V>
int mapSize(Map<K,V> m)
{
   return arraySize(m.entries);
}

template<typename K,typename V>
bool mapHasNext(Map<K,V> m)
{
   return !(m.currentPos>=m.keys.len);
}

template<typename K,typename V>
K mapNextKey(Map<K,V>& m)
{
   m.currentPos++;
   K k = *arrayGet(m.keys, m.currentPos);
   return k;
}

template<typename K,typename V>
V* mapNextValue(Map<K,V>& m)
{
   m.curentPos++;
   V* v = arrayGet(m.values, m.currentPos);
   return v;
}

template<typename K,typename V>
void mapReset(Map<K,V>& m)
{
   m.currentPos=0;
}

template<typename K,typename V>
void mapSortByKeys(Map<K,V>& m,int cmpKK(K,K))
{

}

template<typename K,typename V>
void mapSortByValues(Map<K,V>& m,int cmpVV(V,V))
{
}

#endif
*/
