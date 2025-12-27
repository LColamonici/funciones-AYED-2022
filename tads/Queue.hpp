#ifndef _TQUEUE_TAD_
#define _TQUEUE_TAD_

#include <iostream>
#include "../funciones/lists.hpp"

using namespace std;

template<typename T>
struct Queue
{
   List<T> lst;
};

template<typename T>
Queue<T> queue()
{
   Queue<T> q;
   q.lst = list<T>();
   return q;
}

template<typename T>
T* queueEnqueue(Queue<T>& q,T e)
{
   return listAdd(q.lst, e);
}

template<typename T>
T queueDequeue(Queue<T>& q)
{
   T t = removeFirst(q.lst);
   return t;
}

template<typename T>
bool queueIsEmpty(Queue<T> q)
{
   return q.lst.size==0;
}

template<typename T>
int queueSize(Queue<T> q)
{
   return q.lst.size;
}

#endif
