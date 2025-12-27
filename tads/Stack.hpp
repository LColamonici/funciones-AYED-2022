#ifndef _TSTACK_TAD_
#define _TSTACK_TAD_

#include <iostream>
#include "../funciones/lists.hpp"

using namespace std;

template<typename T>
struct Stack
{
   List<T> lst;
};

template<typename T>
Stack<T> stack()
{
   Stack<T> st;
   st.lst=list<T>();
   return st;
}

template<typename T>
T* stackPush(Stack<T>& st,T e)
{
   return listAddFirst(st.lst, e);
}

template<typename T>
T stackPop(Stack<T>& st)
{
   T ret ;
   ret = listRemoveFirst(st.lst);
   return ret;
}

template<typename T>
bool stackIsEmpty(Stack<T> st)
{
   return st.lst.size==0;
}

template<typename T>
int stackSize(Stack<T> st)
{
   return st.lst.size;;
}

#endif
