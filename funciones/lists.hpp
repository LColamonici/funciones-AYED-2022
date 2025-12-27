#ifndef _TLIST_T_
#define _TLIST_T_

#include <iostream>
#include <stdio.h>

template <typename T>
struct Node
{
   T data;
   Node<T>* sig;
};


template <typename T>
Node<T>* add(Node<T>*& p,T e)
{
   Node<T>* aux = p;

   Node<T>* newNode = new Node<T>;
   newNode->sig=NULL;
   newNode->data=e;

   if(aux==NULL)
   {
      p=newNode;
      return newNode;
   }

   while(aux->sig!=NULL) aux=aux->sig;

   aux->sig=newNode;
   return newNode;
}

template <typename T>
Node<T>* addFirst(Node<T>*& p,T e)
{
   Node<T>* newNode = new Node<T>;

   newNode->data=e;
   newNode->sig=p;
   p=newNode;

   return newNode;
}

template <typename T>
void removeNodeInPos(Node<T>*& first, int pos) //una funcion aparte que me arme yo
{
   if(pos==0)
   {
      Node<T>* oldFirst = first;
      first=first->sig;
      delete oldFirst;
      return;
   }
   Node<T>* aux = first;
   int i=0;
   while(i<pos-1 && aux->sig!=NULL)
   {
      aux=aux->sig;
      i++;
   }

   if(i==0 && aux->sig==NULL)
   {
      first=NULL; //caso especial para cuando solo hay un elemento
      return;
   }

   Node<T>* delNode = aux->sig;
   aux->sig=delNode->sig;
   delete delNode;
}

template <typename T>
void removeLast(Node<T>*& p) //otra funcion que me arme yo xd (creo que me va a servir para el pop()
{
  Node<T>* aux = p;
  int i=0;
  while(aux->sig!=NULL)
  {
     aux=aux->sig;
     i++;
  }
  removeNodeInPos(p, i);
}

template <typename T>
Node<T>* insertNodeInPos(Node<T>*& p, int pos, T data)
{
   if(pos==0)
   {
      return addFirst(p, data);
   }
   int i=0;
   Node<T>* aux=p;
   while(i<pos-1)//no es pos-1??
   {
      aux=aux->sig;
      i++;
   }
   //ahora en aux tengo el nodo de la posicion ANTERIOR a la que quiero
   Node<T>* nodoSig = aux->sig;
   Node<T>* nodoNue = new Node<T>;
   nodoNue->data=data;
   nodoNue->sig=nodoSig;
   aux->sig=nodoNue;
   return nodoNue;
}

template <typename T, typename K>
T remove(Node<T>*& p,K k,int cmpTK(T,K))
{
   T t = (T)0;
   Node<T>* aux=p;
   int i=0;
   while(aux->sig!=NULL)
   {
      if(cmpTK(aux->data, k)==0)
         {
            t=aux->data;
            removeNodeInPos(p, i);
         }
      i++;
   }
   return t;
}

template <typename T>
T removeFirst(Node<T>*& p)
{
   T t = p->data;
   removeNodeInPos(p, 0);
   return t;
}

template <typename T, typename K>
Node<T>* find(Node<T>* p,K k,int cmpTK(T,K))
{
   Node<T>* aux = p;
   while(cmpTK(aux->data, k)!=0 && aux->sig!=NULL)
   {
      aux=aux->sig;
   }
   return (cmpTK(aux->data, k)!=0)?NULL:aux;
}

template <typename T>
Node<T>* orderedInsert(Node<T>*& p,T e,int cmpTT(T,T))
{
   Node<T>* aux=p;
   int i=0;

   while(cmpTT(e, aux->data)>0 && aux->sig!=NULL) //   <---------------------------------ACA se muere
   {
      aux=aux->sig;
      i++;
   }
   return insertNodeInPos(p, i, e);
}

template <typename T>
Node<T>* searchAndInsert(Node<T>*& p,T e,bool& enc,int cmpTT(T,T))
{
   Node<T>* aux=p;
   enc=false;
   while(cmpTT(aux->data, e)!=0)
   {
      aux=aux->sig;
      if(aux->sig==NULL) return add(p, e); //llegue al final de la lista sin coincidencias
   }
   //si llego aca, encontre el elemento
   enc=true;
   return aux;
}

template <typename T>
void sort(Node<T>*& p,int cmpTT(T,T))
{
}

template <typename T>
bool isEmpty(Node<T>* p)
{
   return p==NULL;
}

template <typename T>
void free(Node<T>*& p)
{
   Node<T>* aux = p->sig;
   //Node<T>* auxSig = aux==NULL?NULL:aux->sig;
   p=NULL;
   while(aux!=NULL)
   {
      Node<T>* auxPrev = aux;
      aux=aux->sig;
      delete auxPrev;
   }

}

template <typename T>
Node<T>* push(Node<T>*& p,T e)
{
   return addFirst(p, e);
}

template <typename T>
T pop(Node<T>*& p)
{
   return removeFirst(p);
}

template <typename T>
Node<T>* enqueue(Node<T>*& p,Node<T>*& q,T e)
{
   return add(q, e);
}

template <typename T>
Node<T>* enqueue(Node<T>*& q,T e)
{
   Node<T>* head=q->sig;
   Node<T>* aux= new Node<T>();

   q->sig=aux;
   aux->data=e;
   aux->sig=head;

   return aux;
}

template <typename T>
T dequeue(Node<T>*& p, Node<T>*& q)
{
   return removeFirst(p);
}

template <typename T>
T dequeue(Node<T>*& q)
{
   T t = removeFirst(q->sig);
   return t;
}

#endif
