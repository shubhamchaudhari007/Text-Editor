#ifndef TEXT_EDITOR_H
#define TEXT_EDITOR_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef enum
{
    SUCCESS,
    FAILURE
} Status;

typedef struct node
{
    char data[500];
    struct node *prev;
    struct node *next;
} Node;

typedef struct
{
    Node *head;
    Node *tail;
    Node *cursor;

    int cursorline;
    int cursorpos;
} editor;

typedef struct
{
    char operation[20]; // Operation type ("insert" or "delete")
    char text[500];     // Text involved in the operation
    int cursorLine;     // Line number where operation occurred
    int cursorPos;      // Column position where operation occurred
} Action;

typedef struct
{
    Action *actions; // Dynamic array of actions
    int size;        // Current size of the stack
    int capacity;    // Current capacity of the stack
} DynamicArrayStack;

void handle_command(char *command, editor *text_editor, DynamicArrayStack *stack, DynamicArrayStack *Redo_stack);
void print_text(editor *text_editor);
Status insert_text(char *data, editor *text_editor, DynamicArrayStack *stack, int record);
Status delete_text(char *buff, editor *text_editor, DynamicArrayStack *stack, int record);

void initialize(editor *text_editor);
void initialize1(DynamicArrayStack *stack);
void initialize2(DynamicArrayStack *Redo_stack);
void help();

Status push_stack(DynamicArrayStack *stack, Action *act);
Action pop(DynamicArrayStack *stack);
Status undo(editor *text_editor, DynamicArrayStack *Undo_stack, DynamicArrayStack *Redo_stack);
Status redo(editor *text_editor, DynamicArrayStack *Undo_stack ,DynamicArrayStack *Redo_stack);

void move_up(editor *text_editor);
void move_down(editor *text_editor);
void move_right(editor *text_editor);
void move_left(editor *text_editor);

void free_memory(editor *text_editor, DynamicArrayStack *stack);
Status open_file(char *filename, editor *text_editor, DynamicArrayStack *stack);
void find_text(char *data, editor *text_editor);
Status replace_text(char *old, char *new, editor *text_editor);
Status save_file(char *filename, editor *text_editor);
Status close_file(editor *text_editor);

#endif