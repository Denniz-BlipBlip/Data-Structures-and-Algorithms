#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>

typedef struct Data 
{
  int id;
  char name[20];
}User;

typedef struct Node 
{
  User *data;
  struct Node *right,*left;
  int height;

}Node;

bool checker(Node *node){return node!=NULL;}
int height(Node *node){return !checker(node)?node->height:0;}
int re_balance(Node *node){return !checker(node)?(height(node->left))-(height(node->right)):0;}
int max_int(int a,int b){return (a>b)?a:b;}
void update_height(Node *node){node->height=1+max_int(height(node->left),height(node->right));}

Node *rotate_right(Node *y)
{
  Node *x=y->left;
  Node *t2=x->right;
  x->right=y;
  y->left=t2;
  update_height(y);
  update_height(x);
  return x;
}

Node *rotate_left(Node *x)
{
  Node *y=x->right;
  Node *t2=y->left;
  y->left=x;
  x->right=t2;
  update_height(x);
  update_height(y);
  return y;
}

Node *create_node(char *name,int id)
{
  Node *node=malloc(sizeof *node);
  User *user=malloc(sizeof *user);
  if(!node||!user)exit(1);
  user->id=id;
  snprintf(user->name,sizeof user->name,"%s",name);
  node->data=user;
  node->left=node->right=NULL;
  node->height=0;
  return node;
}

Node *insert(Node *node,char *name,int id)
{
  if(!checker(node))return create_node(name,id);
  if(id>node->data->id)node->right=insert(node->right,name,id);
  if(id<node->data->id)node->left=insert(node->left,name,id);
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
  if(id>node->data->id)node->right=delete(node->right,id);
  else if(id<node->data->id)node->left=delete(node->left,id);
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
      return node->right=delete(node->right,temp->data->id);
    }
  }
  return node;
}

void traversal(Node *node)
{
  if(!checker(node))return;
  traversal(node->left);
  char name[sizeof node->data->name];
  snprintf(node->data->name,sizeof node->data->name,"%s",name);
  printf(name,"%s");
  traversal(node->right);
}
