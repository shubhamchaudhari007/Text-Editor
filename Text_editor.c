#include "text_editor.h"
int record = 1;

int main()
{
    editor text_editor;
    DynamicArrayStack Undo_stack;
    DynamicArrayStack Redo_stack;

    initialize(&text_editor);
    initialize1(&Undo_stack);
    initialize2(&Redo_stack);

    printf("=========================================================\n");
    printf("                        Text Editor                      \n");
    printf("=========================================================\n");

    help();

    while (1)
    {
        char command[200];
        printf("\nEnter Command : ");
        // getchar();
        scanf("%[^\n]", command);
        getchar();
        if (!strcmp(command, "exit"))
        {
            int save;
            printf("Do you want to save ?\n");
            printf("1. Save\n");
            printf("2. Dont Save\n");
            scanf("%d", &save);
            if (save == 1)
            {
                char str[25];
                printf("Enter Filename to save\n");
                scanf(" %[^\n]", str);
                save_file(str, &text_editor);
            }
            free_memory(&text_editor, &Undo_stack);
            printf("👋 Goodbye! Thank you for using Text Editor \n");
            break;
        }
        handle_command(command, &text_editor, &Undo_stack, &Redo_stack);
    }
    return 0;
}

void initialize1(DynamicArrayStack *Undo_stack)
{
    Undo_stack->capacity = 2;
    Undo_stack->size = 0;

    Undo_stack->actions = malloc(sizeof(Action) * Undo_stack->capacity);
}

void initialize2(DynamicArrayStack *Redo_stack)
{
    Redo_stack->capacity = 2;
    Redo_stack->size = 0;

    Redo_stack->actions = malloc(sizeof(Action) * Redo_stack->capacity);
}
void initialize(editor *text_editor)
{
    text_editor->head = NULL;
    text_editor->tail = NULL;
    text_editor->cursor = NULL;

    text_editor->cursorline = 1;
    text_editor->cursorpos = 0;
}

void help()
{
    printf("Text Editor Commands:\n");
    printf("1. insert <text> - Insert text at the current cursor position (user Enter to go for newline) \n");
    printf("2. delete <num_chars> - Delete a number of characters from cursor \n");
    printf("3. Cursor - Cursor movement and positioning\n");
    printf("4. undo - Undo the last operation \n");
    printf("5. redo - Redo the last undone operation \n");
    printf("6. print - Print the current state of the text editor \n");
    printf("7. exit - Exit the text editor \n");

    printf("File Commands\n");
    printf("1. open <File Name> - open the file and you can perform operations\n");
    printf("2. save <file_Name> - save file with new name and modified data\n");
    printf("3. close - close the file\n");
    printf("4. find <text> - Search the test in entire file\n");
    printf("5. replace <text1> <text2> - replace all words of text1 with text2 \n");
}

void handle_command(char *command, editor *text_editor, DynamicArrayStack *Undo_stack, DynamicArrayStack *Redo_stack)
{

    if (!strncmp(command, "insert", 6))
    {
        if (insert_text(command + 7, text_editor, Undo_stack, record) == SUCCESS)
        {
            printf("✅Text Inserted successfully\n");
        }
    }
    else if (!strncmp(command, "delete", 6))
    {
        if (delete_text(command + 7, text_editor, Undo_stack, record) == SUCCESS)
        {
            printf("✅ Deleted %s characters Successfully\n", command + 7);
        }
    }
    else if (!strncmp(command, "cursor", 4))
    {

        int choice;
        printf("1.Move up\n");
        printf("2.Move down\n");
        printf("3.Move right\n");
        printf("4.Move left\n");
        printf("5. exit\n");
        scanf("%d", &choice);
        getchar();
        do
        {
            
            switch (choice)
            {
            case 1:
                move_up(text_editor);
                break;

            case 2:
                move_down(text_editor);
                break;

            case 3:
                move_right(text_editor);
                break;

            case 4:
                move_left(text_editor);
                break;

            case 5:
                break;
            }
        } while (choice != 5);
    }
    else if (!strncmp(command, "undo", 4))
    {
        undo(text_editor, Undo_stack, Redo_stack);
    }
    else if (!strncmp(command, "redo", 4))
    {
        redo(text_editor, Undo_stack, Redo_stack);
    }
    else if (!strncmp(command, "print", 5))
    {
        print_text(text_editor);
    }
    else if (!strncmp(command, "open", 4))
    {
        if (text_editor->head != NULL)
        {
            printf("First close the current editor and then open new file\n");
        }
        else
            open_file(command + 5, text_editor, Undo_stack);
    }
    else if (!strncmp(command, "save", 4))
    {
        save_file(command + 5, text_editor);
    }
    else if (!strncmp(command, "close", 5))
    {
        int in;
        printf("Save and close or close ?\n");
        printf("1. Save and Close\n");
        printf("2. Close\n");
        scanf("%d", &in);
        if (in == 1)
        {
            char str[25];
            printf("Enter Filename to save\n");
            scanf(" %[^\n]", str);
            getchar();
            save_file(str, text_editor);
        }
        close_file(text_editor);
    }
    else if (!strncmp(command, "find", 4))
    {
        find_text(command + 5, text_editor);
    }
    else if (!strncmp(command, "replace", 7))
    {
        char *old = strtok(command + 8, " ");
        char *new = strtok(NULL, " ");
        replace_text(old, new, text_editor);
    }
    else if (!strcmp(command, "help"))
    {
        help();
    }
    else
    {
        printf("❌ Error: Unknown command '%s'.\n Type 'help' for available commands.\n", command);
    }
}