#ifndef _TLIST_TAD_
#define _TLIST_TAD_

#include <iostream>
#include "../funciones/lists.hpp"

using namespace std;

template<typename T>
struct List
{
   Node<T>* n;
   int size;
   int currPos;
};

template<typename T>
List<T> list()
{
   List<T> lst;
   lst.n=NULL;
   lst.size=0;
   lst.currPos=0;
   return lst;
}

template<typename T>
T* listAdd(List<T>& lst,T e)
{
   lst.size++;
   return &(add(lst.n, e)->data);
}

template<typename T>
T* listAddFirst(List<T>& lst,T e)
{
   lst.size++;
   Node<T>* pnt = addFirst(lst.n, e);
   return &(pnt->data);
}

template<typename T,typename K>
T listRemove(List<T>& lst,K k,int cmpTK(T,K))
{
   T t = remove(lst.n, k, cmpTK);
   lst.size--;
   return t;
}

template<typename T>
T listRemoveFirst(List<T>& lst)
{
   T t = removeFirst(lst.n);
   lst.size--;
   return t;
}

template<typename T,typename K>
T* listFind(List<T> lst,K k,int cmpTK(T,K))
{
   return find(lst.n, k, cmpTK);
}

template<typename T>
bool listIsEmpty(List<T> lst)
{
   return lst.size==0;
}

template<typename T>
int listSize(List<T> lst)
{
   return lst.size;
}

template<typename T>
void listFree(List<T>& lst)
{
   free(lst.n);
   lst.size=0;
}

template<typename T>
T* listOrderedInsert(List<T>& lst,T t,int cmpTT(T,T))
{
   Node<T>* n = orderedInsert(lst.n, t, cmpTT);
   lst.size++;
   //T aux = n->data;
   return &(n->data);
}

template<typename T>
void listSort(List<T>& lst,int cmpTT(T,T))
{
   sort(lst, cmpTT);
}

template<typename T>
void listReset(List<T>& lst)
{
   lst.currPos=0;
}

template<typename T>
bool listHasNext(List<T> lst)
{
   return lst.currPos<lst.size;
}

template<typename T>
T* listNext(List<T>& lst)
{
   Node<T>* aux = lst.n;
   for(int i=0;i<lst.currPos;i++)
   {
      aux=aux->sig;
   }
   lst.currPos++;
   return &(aux->data);
}

template<typename T>
T* listNext(List<T>& lst,bool& endOfList)
{
   T* t = listNext(lst);
   endOfList=(!listHasNext(lst));
   return t;
}

#endif
