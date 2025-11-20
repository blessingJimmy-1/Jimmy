#include "snake.h"

/**
 * @brief Set the number of score, rows, columns and the initial direction.
 *
 * @param status The status of the game.
 * @param score The score of the game.
 * @param numRows The number of rows in the game.
 * @param numCols The number of columns in the game.
 * @param currentDirection The direction of snake at the current frame.
 * @return The created Game object.
 */
Game createGame(void)
{
    Game game = {
        .status = GS_Preparing,
        .score = 0,
        .numRows = NUM_ROWS,
        .numCols = NUM_COLS,
        .currentDirection = Up,
    };
    game.pSnakeHead = createSnake(&game);
    for (int i = 0; i < MAX_FOODS; i++)
    {
        game.foods[i].pos.row = -1;
        game.foods[i].pos.col = -1;
    }
    // Create foods.
    for (int i = 0; i < MAX_FOODS; i++)
    {
        game.foods[i] = createFood(&game);
    }

    return game;
}

void printInitialGame(const Game *pGame)
{
    // Clear the screen first.
    clear_screen();

    // Draw the walls.
    for (int i = 0; i < pGame->numRows; i++)
    {
        for (int j = 0; j < pGame->numCols; j++)
        {
            if (i == 0 || i == pGame->numRows - 1 || j == 0 || j == pGame->numCols - 1)
            {
                wprintf(WALL_STR);
            }
            else
            {
                wprintf(AIR_STR);
            }
        }
        wprintf(L"\n");
    }

    // Draw the snake.
    SnakeNode *pcur = pGame->pSnakeHead;
    move_cursor(pcur->pos.row, 2 * pcur->pos.col);
    wprintf(HEAD_STR);
    pcur = pcur->next;
    while (pcur != NULL)
    {
        move_cursor(pcur->pos.row, 2 * pcur->pos.col);
        wprintf(BODY_STR);
        pcur = pcur->next;
    }

    // Draw the food
    for (int i = 0; i < MAX_FOODS; i++)
    {
        move_cursor(pGame->foods[i].pos.row, 2 * pGame->foods[i].pos.col);
        wprintf(FOOD_STR);
    }

    // Print the prompt
    move_cursor(pGame->numRows + 1, 0);
    wprintf(L"Snake needs food! (control by w/a/s/d)\n");

    // Print the score
    move_cursor(pGame->numRows + 2, 0);
    wprintf(L"Score: %d", pGame->score);
}

/**
 * @brief Create a snake with INIT_SNAKE_LENGTH length.
 * @param pGame The pointer that points to the object Game.
 * @return The head of the snake, which should be a pointer of type SnakeNode.
 */
SnakeNode *createSnake(const Game *pGame)
{
    // Create the snake head at the center of the game area
    SnakeNode *head = (SnakeNode *)malloc(sizeof(SnakeNode));
    head->pos.row = pGame->numRows / 2;
    head->pos.col = pGame->numCols / 2;
    head->next = NULL;
    
    // Create the snake body with INIT_SNAKE_LEN length
    SnakeNode *current = head;
    for (int i = 1; i < INIT_SNAKE_LEN; i++)
    {
        SnakeNode *newNode = (SnakeNode *)malloc(sizeof(SnakeNode));
        newNode->pos.row = head->pos.row + i;  // Snake grows downward initially
        newNode->pos.col = head->pos.col;
        newNode->next = NULL;
        
        current->next = newNode;
        current = newNode;
    }
    
    return head;
}

Food createFood(const Game *pGame)
{
    Food food;
    do
    {
        food.pos.row = rand() % (NUM_ROWS - 2) + 1;
        food.pos.col = rand() % (NUM_COLS - 2) + 1;
    } while (isFoodOnSnake(pGame->pSnakeHead, food) || isFoodOnFoods(pGame->foods, food));
    return food;
}

/**
 * @brief Get the input from the keyboard; change the moving direction of
 * the snake.
 * @param pGame The pointer to the object Game.
 */
void getSnakeMovement(Game *pGame)
{
    if (kbhit())
    {
        switch (getch())
        {
        case 'w':
            if (pGame->currentDirection != Down)  // Prevent moving in opposite direction
                pGame->currentDirection = Up;
            break;
        case 's':
            if (pGame->currentDirection != Up)
                pGame->currentDirection = Down;
            break;
        case 'a':
            if (pGame->currentDirection != Right)
                pGame->currentDirection = Left;
            break;
        case 'd':
            if (pGame->currentDirection != Left)
                pGame->currentDirection = Right;
            break;
        default:
            break;
        }
    }
}

/**
 * @brief create a new invisible snakehead according to the current direction.
 * @return A pointer to SnakeNode that represents the new snake head.
 */
SnakeNode *createNewSnakeHead(const Game *pGame)
{
    SnakeNode *newHead = (SnakeNode *)malloc(sizeof(SnakeNode));
    newHead->pos = pGame->pSnakeHead->pos;  // Start from current head position
    
    // Calculate new position based on current direction
    switch (pGame->currentDirection)
    {
    case Up:
        newHead->pos.row--;
        break;
    case Down:
        newHead->pos.row++;
        break;
    case Left:
        newHead->pos.col--;
        break;
    case Right:
        newHead->pos.col++;
        break;
    }
    
    newHead->next = NULL;
    return newHead;
}

/**
 * @brief Check if the snake hits the wall.
 * @return True if the new head is out of the wall.
 */
bool snakeHitWall(const Game *pGame, SnakeNode *pNewHead)
{
    return (pNewHead->pos.row <= 0 || pNewHead->pos.row >= pGame->numRows - 1 ||
            pNewHead->pos.col <= 0 || pNewHead->pos.col >= pGame->numCols - 1);
}

/**
 * @brief Check if the snake hits itself.
 * @return True if the new head hit the snake itself.
 */
bool snakeHitSelf(const Game *pGame, SnakeNode *pNewHead)
{
    SnakeNode *current = pGame->pSnakeHead;
    while (current != NULL)
    {
        if (current->pos.row == pNewHead->pos.row && current->pos.col == pNewHead->pos.col)
        {
            return true;
        }
        current = current->next;
    }
    return false;
}

/**
 * @brief Check if the snake crushed on obstacles. If so, the status of the
 * game should be set to lose.
 * @return True if the new head crushed on obstables.
 */
bool snakeDie(const Game *pGame, SnakeNode *pNewHead)
{
    return snakeHitWall(pGame, pNewHead) || snakeHitSelf(pGame, pNewHead);
}

/**
 * @brief Check if the snake eats the food. If so, make a new food and make the head appear and append the new head,
 * then increase the score.
 * @return True if the snake eats the food.
 */
/**
 * @brief Check if the snake eats the food. If so, make a new food and make the head appear and append the new head,
 * then increase the score.
 * @return True if the snake eats the food.
 */
bool snakeEatFood(Game *pGame, SnakeNode *pNewHead)
{
    for (int i = 0; i < MAX_FOODS; i++)
    {
        if (pGame->foods[i].pos.row == pNewHead->pos.row && 
            pGame->foods[i].pos.col == pNewHead->pos.col)
        {
            // 先清除原来蛇头位置的显示
            move_cursor(pGame->pSnakeHead->pos.row, 2 * pGame->pSnakeHead->pos.col);
            wprintf(BODY_STR);
            
            // Snake eats food - append new head to the snake
            pNewHead->next = pGame->pSnakeHead;
            pGame->pSnakeHead = pNewHead;
            
            // 显示新的蛇头
            move_cursor(pGame->pSnakeHead->pos.row, 2 * pGame->pSnakeHead->pos.col);
            wprintf(HEAD_STR);
            
            // Increase score
            pGame->score++;
            
            // Create new food to replace the eaten one
            pGame->foods[i] = createFood(pGame);
            
            // Update food display
            move_cursor(pGame->foods[i].pos.row, 2 * pGame->foods[i].pos.col);
            wprintf(FOOD_STR);
            
            // Update score display
            move_cursor(pGame->numRows + 2, 0);
            wprintf(L"Score: %d", pGame->score);
            
            return true;
        }
    }
    return false;
}

/**
 * @brief Check if the food is on the snake.
 * @return True if the food is on the snake, false otherwise.
 */
bool isFoodOnSnake(const SnakeNode *pSnakeHead, const Food food)
{
    const SnakeNode *current = pSnakeHead;
    while (current != NULL)
    {
        if (current->pos.row == food.pos.row && current->pos.col == food.pos.col)
        {
            return true;
        }
        current = current->next;
    }
    return false;
}

/**
 * @brief Check if the food is on the foods.
 * @return True if the food is on the foods, false otherwise.
 */
bool isFoodOnFoods(const Food foods[], const Food food)
{
    for (int i = 0; i < MAX_FOODS; i++)
    {
        if (foods[i].pos.row == food.pos.row && foods[i].pos.col == food.pos.col)
        {
            return true;
        }
    }
    return false;
}

/**
 * @brief Move the snake by one step.
 *
 */
void snakeMoveNormal(Game *pGame, SnakeNode *pNewHead)
{
    // Append new head to the snake
    pNewHead->next = pGame->pSnakeHead;
    pGame->pSnakeHead = pNewHead;
    
    // Find the tail and remove it
    SnakeNode *current = pGame->pSnakeHead;
    SnakeNode *prev = NULL;
    
    while (current->next != NULL)
    {
        prev = current;
        current = current->next;
    }
    
    // Remove tail from display
    move_cursor(current->pos.row, 2 * current->pos.col);
    wprintf(AIR_STR);
    
    // Free the tail node
    if (prev != NULL)
    {
        prev->next = NULL;
    }
    free(current);
    
    // Update head display
    move_cursor(pGame->pSnakeHead->pos.row, 2 * pGame->pSnakeHead->pos.col);
    wprintf(HEAD_STR);
    
    // Update the body segment that was previously the head
    if (pGame->pSnakeHead->next != NULL)
    {
        move_cursor(pGame->pSnakeHead->next->pos.row, 2 * pGame->pSnakeHead->next->pos.col);
        wprintf(BODY_STR);
    }
}

/**
 * @brief Destroy the snake, free all the nodes of the snake.
 */
void destroySnake(SnakeNode *pHead)
{
    SnakeNode *current = pHead;
    while (current != NULL)
    {
        SnakeNode *next = current->next;
        free(current);
        current = next;
    }
}

/**
 * @brief Destroy the game.
 */
void destroyGame(Game *pGame)
{
    destroySnake(pGame->pSnakeHead);
    pGame->pSnakeHead = NULL;
}

bool gameEnds(Game *pGame)
{
    if (pGame->status == GS_Lose)
    {
        move_cursor(pGame->numRows + 2, 0);
        wprintf(L"Game Over! Your score is %d\n", pGame->score);
        return true;
    }
    if (pGame->score == WIN_SCORE)
    {
        pGame->status = GS_Win;
        move_cursor(pGame->numRows + 2, 0);
        wprintf(L"Congratulations! You win!\n");
        return true;
    }
    return false;
}

void runGame(Game *pGame)
{
    // Check if the terminal size is too small.
    if (is_terminal_size_small(NUM_ROWS, NUM_COLS))
    {
        return;
    }
    // Print the frame and initial snake and food.
    printInitialGame(pGame);
    pGame->status = GS_Running;
    clock_t lastSnakeMoveTime = clock();
    while (1)
    {
        exit_on_sigint();
        if (gameEnds(pGame))
            break;
        getSnakeMovement(pGame);
        clock_t currentTime = clock();
        if ((double)(currentTime - lastSnakeMoveTime) / CLOCKS_PER_SEC >=
            SEC_PER_SNAKE_MOVE)
        {
            lastSnakeMoveTime = currentTime;
            if (gameEnds(pGame))
                break;

            // Create a new invisible head which is the next one step
            // forward, and check if the snake hits the wall or itself,
            // but you should not make it appear if it hits the wall or itself.
            SnakeNode *pNewHead = createNewSnakeHead(pGame);

            if (snakeDie(pGame, pNewHead))
            {
                // If the snake hits the wall or itself,
                // free the new head and end the game.
                // The operations should be handled in related functions but not here.
                pGame->status = GS_Lose;
                free(pNewHead);
                continue;  // Skip the rest of the loop
            }
            
            // Check if snake eats food
            if (snakeEatFood(pGame, pNewHead))
            {
                // If the snake eats the food, make the head appear
                // and append the new head, meanwhile increase the score.
                // The operations should be handled in snakeEatFood() but not here.
                // snakeEatFood() 函数内部已经处理了这些操作
            }
            else
            {
                // If snake didn't eat a food, we should move the snake,
                // and the operations should be handled in snakeMoveNormal().
                snakeMoveNormal(pGame, pNewHead);
            }
        }
    }
}

int main(void)
{
    setlocale(LC_ALL, "");
    srand((unsigned int)time(NULL));  // 添加随机数种子
    prepareGame();
    Game game = createGame();
    runGame(&game);
    destroyGame(&game);
    return 0;
}