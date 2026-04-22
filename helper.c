#include "text_editor.h"
extern int record;

int min(int a, int b)
{
    return (a > b) ? b : a;
}

Status insert_text(char *data, editor *text_editor, DynamicArrayStack *Undo_stack, int record)
{

    if (text_editor->head == NULL)
    {
        Node *new = malloc(sizeof(Node));
        if (new == NULL)
            return FAILURE;
        strcpy(new->data, data);
        new->next = NULL;
        new->prev = NULL;

        int prevcurpos = text_editor->cursorpos;
        int prevline = text_editor->cursorline;

        text_editor->head = new;
        text_editor->tail = new;
        text_editor->cursor = new;
        text_editor->cursorline = 1;
        text_editor->cursorpos = strlen(data);

        Action cre;
        strcpy(cre.operation, "insert");
        strcpy(cre.text, data);
        cre.cursorLine = prevline;
        cre.cursorPos = prevcurpos;

        if (record)
            push_stack(Undo_stack, &cre);

        return SUCCESS;
    }

    if (strlen(data) == 0)
    {
        Node *new = malloc(sizeof(Node));
        new->prev = NULL;
        new->next = NULL;

        int oldpos = text_editor->cursorpos;
        int oldline = text_editor->cursorline;

        if (text_editor->cursorpos < strlen(text_editor->cursor->data))
        {
            char predata[500];
            strcpy(predata, text_editor->cursor->data + text_editor->cursorpos);
            text_editor->cursor->data[text_editor->cursorpos] = '\0';
            strcpy(new->data, predata);
        }
        else
        {
            new->data[0] = '\0';
        }

        Node *nextnode = text_editor->cursor->next;

        new->prev = text_editor->cursor;
        new->next = nextnode;

        text_editor->cursor->next = new;

        if (nextnode != NULL)
            nextnode->prev = new;

        if (text_editor->cursor == text_editor->tail)
            text_editor->tail = new;

        text_editor->cursor = new;
        text_editor->cursorline++;
        text_editor->cursorpos = 0;

        Action act;
        strcpy(act.operation, "newline");
        act.cursorLine = oldline;
        act.cursorPos = oldpos;
        if (record)
            push_stack(Undo_stack, &act);
        return SUCCESS;
    }

    int prevpos = text_editor->cursorpos;
    int prevline = text_editor->cursorline;

    char leftstr[500];
    char rightstr[500];
    int i = 0;
    for (; i < text_editor->cursorpos; i++)
    {
        leftstr[i] = text_editor->cursor->data[i];
    }
    leftstr[i] = '\0';

    int j = text_editor->cursorpos;
    int len = strlen(text_editor->cursor->data);
    for (; j < len; j++)
    {
        rightstr[j - text_editor->cursorpos] = text_editor->cursor->data[j];
    }
    rightstr[j - text_editor->cursorpos] = '\0';

    // strcpy(text_editor->cursor->data, "");
    text_editor->cursor->data[0] = '\0';
    strcat(text_editor->cursor->data, leftstr);
    strcat(text_editor->cursor->data, data);
    strcat(text_editor->cursor->data, rightstr);

    text_editor->cursorpos += strlen(data);

    Action act;
    strcpy(act.operation, "insert");
    strcpy(act.text, data);
    act.cursorPos = prevpos;
    act.cursorLine = prevline;

    if (record)
        push_stack(Undo_stack, &act);

    return SUCCESS;
}

Status push_stack(DynamicArrayStack *Undo_stack, Action *act)
{
    if (Undo_stack->size == Undo_stack->capacity)
    {
        Undo_stack->capacity *= 2;
        Undo_stack->actions = realloc(Undo_stack->actions, sizeof(Action) * Undo_stack->capacity);

        if (Undo_stack->actions == NULL)
            return FAILURE;
    }

    Undo_stack->actions[Undo_stack->size] = *act;

    Undo_stack->size++;

    return SUCCESS;
}

void print_text(editor *text_editor)
{

    Node *curr = text_editor->head;

    printf("-----------------------------------------------------\n");
    int count = 1;
    while (curr)
    {
        printf("Line %d : %s\n", count++, curr->data);
        curr = curr->next;
    }
    printf("Cursor position: Line %d,Column %d\n", text_editor->cursorline, text_editor->cursorpos);
    printf("-----------------------------------------------------\n");
}

void free_memory(editor *text_editor, DynamicArrayStack *Undo_stack)
{
    Node *curr = text_editor->head;

    while (curr)
    {
        Node *temp = curr->next;
        free(curr);
        curr = temp;
    }

    free(Undo_stack->actions);
    // free(Undo_stack);
}

Status open_file(char *filename, editor *text_editor, DynamicArrayStack *Undo_stack)
{
    FILE *fp;
    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Error : File %s not found\n", filename);
        return FAILURE;
    }

    printf("✅File '%s' opened Successfully \n", filename);
    char buff[500];
    int line = 0;
    int characters = 0;
    while (fscanf(fp, "%[^\n]", buff) != EOF)
    {
        line++;
        characters += strlen(buff) + 1;
        fgetc(fp); // to consume \n we can not use getchar here because we are reading from file
        insert_text(buff, text_editor, Undo_stack, 1);
    }
    fclose(fp);

    printf("📄 Loaded %d lines, %d characters.\n", line, characters - 1);
    return SUCCESS;
}

Status delete_text(char *buff, editor *text_editor, DynamicArrayStack *Undo_stack, int record)
{

    int n = atoi(buff);

    if (text_editor->cursor == NULL)
    {
        printf("❌Error : No text Available\n");
        return FAILURE;
    }

    Node *curr = text_editor->cursor;
    int len = strlen(curr->data);

    if (text_editor->cursorpos == 0)
    {
        printf("❌Error : Cursor at begining nothig to delete \n");
        return FAILURE;
    }

    if (n > text_editor->cursorpos)
    {
        printf("❌Error : cannot delete %d characters , only %d characters available \n", n, text_editor->cursorpos);
        return FAILURE;
    }

    int index = text_editor->cursorpos - n;
    char del[100];

    strncpy(del, curr->data + index, n);
    del[n] = '\0';

    memmove(curr->data + index, curr->data + text_editor->cursorpos, len - text_editor->cursorpos + 1);

    // curr->data[index] = '\0';

    Action act;
    strcpy(act.text, del);
    strcpy(act.operation, "delete");
    act.cursorPos = text_editor->cursorpos;
    act.cursorLine = text_editor->cursorline;

    text_editor->cursorpos -= n;
    if (record)
        push_stack(Undo_stack, &act);

    return SUCCESS;
}

void find_text(char *data, editor *text_editor)
{
    Node *curr = text_editor->head;
    int line = 1;
    int count = 0;
    while (curr)
    {
        char *p = strstr(curr->data, data);
        while (p != NULL)
        {
            count++;
            printf("🔍 found %s at line %d,Column %ld \n", data, line, p - curr->data);
            p = strstr(p + 1, data);
        }
        line++;
        curr = curr->next;
    }
    printf("Search completed. %d matches found\n", count);
}

Status save_file(char *filename, editor *text_editor)
{

    FILE *fp;
    fp = fopen(filename, "w");

    if (fp == NULL)
    {
        printf("Error : unable to open file %s\n", filename);
        return FAILURE;
    }

    int line = 0;
    int characters = 0;
    Node *curr = text_editor->head;
    while (curr->next)
    {
        fprintf(fp, "%s\n", curr->data);
        line++;
        characters += strlen(curr->data) + 1;
        curr = curr->next;
    }
    fprintf(fp, "%s", curr->data);
    line++;
    characters += strlen(curr->data);

    fclose(fp);
    printf("Saved %d lines,%d characters\n", line, characters);
    return SUCCESS;
}

Status close_file(editor *text_editor)
{
    Node *curr = text_editor->head;

    while (curr)
    {
        Node *next = curr->next;
        free(curr);
        curr = next;
    }

    text_editor->head = NULL;
    text_editor->tail = NULL;
    text_editor->cursor = NULL;

    text_editor->cursorpos = 0;
    text_editor->cursorline = 0;

    printf("File Closed Successfully \n");
    return SUCCESS;
}

Status replace_text(char *old, char *new, editor *text_editor)
{

    if (!strcmp(old, new))
        return SUCCESS;

    Node *curr = text_editor->head;
    int count = 0;
    while (curr)
    {
        char *p = strstr(curr->data, old);
        while (p != NULL)
        {
            int index1 = p - curr->data;
            char left[500] = "";
            int i = 0;
            for (; i < index1; i++)
            {
                left[i] = curr->data[i];
            }
            left[i] = '\0';

            int index2 = index1 + strlen(old);
            char right[500] = "";
            for (i = index2; curr->data[i] != '\0'; i++)
            {
                right[i - index2] = curr->data[i];
            }
            right[i - index2] = '\0';

            strcat(left, new);
            strcat(left, right);

            strcpy(curr->data, left);
            count++;

            p = strstr(curr->data + index1 + strlen(new), old);
        }

        curr = curr->next;
    }
    printf("Replaced %d Occurances\n", count);
    return SUCCESS;
}

void move_up(editor *text_editor)
{

    if (text_editor->cursor == NULL)
    {
        printf("No text available\n");
        return;
    }
    if (text_editor->cursor->prev != NULL)
    {
        text_editor->cursor = text_editor->cursor->prev;
        text_editor->cursorline--;

        int len = strlen(text_editor->cursor->data);

        text_editor->cursorpos = min(text_editor->cursorpos, len);
    }
    else
    {
        printf("invalid operation\n");
    }
}

void move_down(editor *text_editor)
{

    if (text_editor->cursor == NULL)
    {
        printf("No text available\n");
        return;
    }
    if (text_editor->cursor->next != NULL)
    {
        text_editor->cursor = text_editor->cursor->prev;
        text_editor->cursorline++;

        int len = strlen(text_editor->cursor->data);

        text_editor->cursorpos = min(text_editor->cursorpos, len);
    }
    else
    {
        printf("invalid operation\n");
    }
}

void move_right(editor *text_editor)
{

    if (text_editor->cursor == NULL)
    {
        printf("No text available\n");
        return;
    }
    int len = strlen(text_editor->cursor->data);
    if (text_editor->cursorpos < len)
    {
        text_editor->cursorpos++;
    }
    else if (text_editor->cursor->next != NULL)
    {
        text_editor->cursor = text_editor->cursor->next;
        text_editor->cursorpos = 0;
        text_editor->cursorline++;
    }
    else
    {
        printf("Already at end of file\n");
    }
}

void move_left(editor *text_editor)
{
    if (text_editor->cursor == NULL)
    {
        printf("No text available\n");
        return;
    }
    // int len = strlen(text_editor->cursor->data);
    if (text_editor->cursorpos > 0)
    {
        text_editor->cursorpos--;
    }
    else if (text_editor->cursor->prev != NULL)
    {
        text_editor->cursor = text_editor->cursor->prev;
        text_editor->cursorpos = strlen(text_editor->cursor->data);
        text_editor->cursorline--;
    }
    else
    {
        printf("Already at start of file\n");
    }
}

Action pop(DynamicArrayStack *Undo_stack)
{

    return Undo_stack->actions[--Undo_stack->size];
}

void set_cursor(editor *text_editor, int line, int pos)
{
    Node *curr = text_editor->head;
    int count = 1;

    while (curr && count < line)
    {
        curr = curr->next;
        count++;
    }

    if (curr == NULL)
        return;

    text_editor->cursor = curr;
    text_editor->cursorline = line;

    int len = strlen(curr->data);
    text_editor->cursorpos = (pos <= len) ? pos : len;
}

Status undo(editor *text_editor, DynamicArrayStack *Undo_stack, DynamicArrayStack *Redo_stack)
{
    // printf("inside undo");
    if (Undo_stack->size == 0)
    {
        printf("nothing to undo\n");
        return FAILURE;
    }

    Action act = pop(Undo_stack);

    set_cursor(text_editor, act.cursorLine, act.cursorPos);

    if (!strcmp(act.operation, "insert"))
    {
        int data = strlen(act.text);

        text_editor->cursorpos += data;
        char buff[50];
        snprintf(buff, 50, "%d", data);
        delete_text(buff, text_editor, Undo_stack, 0);

        // return SUCCESS;
    }
    else if (!strcmp(act.operation, "delete"))
    {
        insert_text(act.text, text_editor, Undo_stack, 0);
    }
    else if (!strcmp(act.operation, "newline"))
    {

        // set_cursor(text_editor, act.cursorLine, act.cursorPos);

        Node *curr = text_editor->cursor->next;

        if (curr == NULL || curr->prev == NULL)
        {
            return FAILURE;
        }

        Node *prev = curr->prev;

        text_editor->cursor = prev;
        text_editor->cursorline--;
        text_editor->cursorpos = strlen(prev->data);

        strcat(prev->data, curr->data);

        prev->next = curr->next;

        if (curr->next)
        {
            curr->next->prev = prev;
        }
        else
        {
            text_editor->tail = prev;
        }

        free(curr);
    }

    push_stack(Redo_stack, &act);

    return SUCCESS;
}

Status redo(editor *text_editor,DynamicArrayStack *Undo_stack,DynamicArrayStack *Redo_stack)
{
    if (Redo_stack->size == 0)
    {
        printf("nothing to undo\n");
        return FAILURE;
    }

    Action act = pop(Redo_stack);

    set_cursor(text_editor, act.cursorLine, act.cursorPos);

    if (!strcmp(act.operation, "insert"))
    {
        insert_text(act.text, text_editor, NULL, 0);
    }
    else if (!strcmp(act.operation, "delete"))
    {
        int data = strlen(act.text);
        text_editor->cursorpos += data;
        char buff[50];
        snprintf(buff, 50, "%d", data);
        delete_text(buff, text_editor, NULL, 0);
    }
    else if (!strcmp(act.operation, "newline"))
    {
        //char data[5] = "";
        insert_text("", text_editor, NULL, 0);
    }

    push_stack(Undo_stack, &act);
    return SUCCESS;
}
