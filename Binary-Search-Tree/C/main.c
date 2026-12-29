#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

struct Data 
{
  char name[20];
  int id;
};

struct Node 
{
  struct Data *data;
  struct Node *right,*left;
};

typedef struct Data User;
typedef struct Node Node;

bool checker(Node *node){return node!=NULL;}

Node *insert(const char *name,int id)
{
  Node *node=malloc(sizeof *node);
  User *user=malloc(sizeof *user);
  if(!node||!user)exit(1);
  user->id=id;
  snprintf(user->name,sizeof user->name,"%s",name);
  node->data=user;
  node->left=node->right=NULL;
  return node;
}

Node *insert_node(Node *node,const char *name,int id)
{
  if(!checker(node))return insert(name,id);
  if(id>node->data->id)return node->right=insert_node(node->right,name,id);
  if(id<node->data->id)return node->left=insert_node(node->left,name,id);
  return node;
}

Node *find_min(Node *node)
{
  while(!checker(node)||!checker(node->left))node=node->left;
  return node;
}

Node *delete(Node *node,int id)
{
  if(!checker(node))return NULL;
  if(id>node->data->id)return node->right=delete(node->right,id);
  else if(id<node->data->id)return node->left=delete(node->left,id);
  else 
  {
    if(!checker(node->left))
    {
      Node *temp=node->right;
      free(node->right);
      free(node);
      return temp;
    }
    else if(!checker(node->right))
    {
      Node *temp=node->left;
      free(node->left);
      free(node);
      return temp;
    }
    else 
    {
      Node *temp=find_min(node->right);
      node->data=temp->data;
      return  node->right=delete(node->right,temp->data->id);
    }
  }
  return node;
}

bool search_node(Node *node,int id)
{
  if(!checker(node))return false;
  if(id>node->data->id)return search_node(node->right,id);
  if(id<node->data->id)return search_node(node->left,id);
  return true;
}

void show_data(Node *node)
{
  if(!checker(node))return;
  show_data(node->left);
  char name[sizeof node->data->name];
  snprintf(node->data->name,sizeof node->data->name,"%s",name);
  printf("Data name: %s",name);
  show_data(node->right);
}
