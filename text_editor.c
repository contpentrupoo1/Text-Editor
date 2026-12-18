#include "text_editor.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

TextEditor *create_table(const char *filename, const char *text,
                         int global_cursor) {
  
  TextEditor *test = malloc(sizeof(*test));
  if(!test)
  {
    return NULL;
  }
  FILE *f = NULL;
  int ok = 0;
  if(filename)
  {
    f = fopen(filename, "rb");
    ok = 1;
  }
  if(ok == 1)
  {
    fseek(f, 0, SEEK_END);
    long long int size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *temp = malloc(size + 1);
    fread(temp, 1, size, f);
    fclose(f);
    temp[size] = '\0';
    test->original.data = (char *)temp;
    test->original.length = size;
  }
  else {
    test->original.data = (char *)text;
    test->original.length = strlen(text);
  }
  test->add.data = NULL;
  test->add.length = 0;
  //test->current = test->original.length
  if(global_cursor < 0)
  {
    test->current = 0;
  }
  if(global_cursor > test->original.length)
  {
    test->current = test->original.length;
  }
  if(global_cursor > 0 && global_cursor < test->original.length)
  {
    test->current = global_cursor;
  }

  // TODO: Implement this function
  /*
  FILE *f = fopen(filename, "r");
  if(!f)
  {
    return NULL;
  }
  char line[100];
  while(fgets(line, 100, f))
  {
    printf("Ceva\n");
  }
  */
  /*
  TextEditor *test = malloc(sizeof(*test));
  if(!test)
  {
    return NULL;
  }
  test->original.data = (char *)text;
  test->original.length = strlen(text);
  test->add.data = NULL;
  test->add.length = 0;
  test->root = NULL;
  test->root->height = 0;
  test->root->subtreelength = 0;
  test->root->left = NULL;
  test->root->right = NULL;
  Piece p;
  p.buffer = &test->original;
  p.start = 0;
  p.length = test->original.length;
  test->current = test->original.length;
  return test;
  */
  //return NULL;
}

void advance_cursor(TextEditor *editor, int advance) {
  // TODO: Implement this function
}

int show_global_cursor(TextEditor *editor) {
  // TODO: Implement this function
  return 0;
}

int show_total_len(TextEditor *editor) {
  // TODO: Implement this function
  return 0;
}

void add_text(TextEditor *editor, char *text) {
  // TODO: Implement this function
}

void delete_text(TextEditor *editor, int length) {
  // TODO: Implement this function
}

char *extract_current_text(TextEditor *editor) {
  // TODO: Implement this function
  return NULL;
}

void save_current_text(TextEditor *editor, const char *filename, 
                       char **text, int *global_cursor) {
  // TODO: Implement this function
} 
 
AVLnode *createtree(Piece piece)
{ 
  AVLnode *root = malloc(sizeof(*root));
  root->piece = piece;
  root->left = NULL;
  root->right = NULL;
  root->height = 1;
  root->subtreelength = piece.length;
  return root;
}

static void updatenode(AVLnode *n)
{
  if(!n)
  {
    return;
  }
  if(n->left->height > n->right->height)
  {
    n->height = 1 + n->left->height;
  }
  else {
    n->height = 1 + n->right->height;
  }
  n->subtreelength = n->left->subtreelength + n->piece.length + n->right->subtreelength;
}

static AVLnode *rotateright(AVLnode *y)
{
  AVLnode *x = y->left;
  AVLnode *T2 = x->right;
  x->right = y;
  y->left = T2;
  updatenode(y);
  updatenode(x);
  return x;
}

static AVLnode *rotateleft(AVLnode *x)
{
  AVLnode *y = x->right;
  AVLnode *T2 = y->left;
  y->left = x;
  x->right = T2;
  updatenode(x);
  updatenode(y);
  return y;
}

static int balancefactor(AVLnode *n)
{
  return n ? n->left->height - n->right->height : 0;
}

static AVLnode *rebalance(AVLnode *n)
{
  int bf = balancefactor(n);
  if(bf > 1)
  {
    if(balancefactor(n->left) < 0)
    {
      n->left = rotateleft(n->left);
    }
    return rotateright(n);
  }

  if(bf < -1)
  {
    if(balancefactor(n->right) > 0)
    {
      n->right = rotateright(n->right);
    }
    return rotateleft(n);
  }

  return n;
}

AVLnode *avlinsert(AVLnode *node, AVLnode *newnode, int pos)
{
  if(!node)
  {
    return NULL;
  }
  int left_len = node->left->subtreelength;
  if(pos <= left_len)
  {
    node->left = avlinsert(node->left, newnode, pos);
  }
  else {
    node->right = avlinsert(node->right, newnode, pos - left_len - node->piece.length);
  }
  updatenode(node);
  return rebalance(node);
}

static AVLnode *findmin(AVLnode *n)
{
  while(n->left)
  {
    n = n->left;
  }
  return n;
}

AVLnode *avldelete(AVLnode *node, int pos)
{
  if(!node)
  {
    return NULL;
  }
  int left_len = node->left->subtreelength;
  if(pos < left_len)
  {
    node->left = avldelete(node->left, pos);
  }
  else if(pos >= left_len + node->piece.length)
  {
    node->right = avldelete(node->right, pos - left_len - node->piece.length);
  }
  else {
    if(!node->left || !node->right)
    {
      AVLnode *temp = node->left ? node->left : node->right;
      free(node);
      return temp;
    }
    else {
      AVLnode *after = findmin(node->right);
      node->piece = after->piece;
      node->right = avldelete(node->right, 0);
    }
  }
  updatenode(node);
  return rebalance(node);
}