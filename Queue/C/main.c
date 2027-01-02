#include<stdio.h>
#include<stdbool.h>
#include <stdlib.h>

typedef struct Node 
{
  struct Node *next;
  char name[20];
}Node;

Node *front=NULL,*rear=NULL;
int size=0;
bool is_empty(){return front==NULL;}

Node *insert_node(char *name)
{
  Node *node=malloc(sizeof *node);
  if(!node)exit(1);
  snprintf(node->name,sizeof node->name,"%s",name);
  node->next=NULL;
  return node;
}

void enqueue(char *name)
{
  Node *node=insert_node(name);
  if(is_empty())
  {
    front=node;
    rear=node;
    size++;
  }
  else 
  {
    rear=node->next;
    rear=node;
    size++;
  }
}

void dequeue(char *name)
{
  Node *node=insert_node(name);
  if(is_empty())
  {

  }
}
