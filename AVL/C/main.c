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
