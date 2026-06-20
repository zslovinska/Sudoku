#include "sudoku.h"
#include <string.h>

// TODO: Remove this macro and all its uses in the code before submitting
//       your solution for review!
#define UNUSED(A) ((void) (A))

/* ************************************************************** *
 *               Functions required by assignment                 *
 * ************************************************************** */
// used functions declaration
static int row_bitset(unsigned int sudoku[9][9], int row_index);
static int col_bitset(unsigned int sudoku[9][9], int col_index);
static int get_number_from_position(unsigned int sudoku[9][9], int row, int col); // to get the number from sudoku[row][col]
bool bitset_is_unique(unsigned int original);
static int box_bitset(unsigned int sudoku[9][9], int row_index, int col_index);
static int print_error(int error_num);

bool eliminate_row(unsigned int sudoku[9][9], int row_index)
{

    bool change = false; //to determine whether we changed something in the sudoku
    unsigned int bitset = row_bitset(sudoku,row_index);

    for (int i = 0; i < 9; i++)
    {
        unsigned int num = sudoku[row_index][i];
        if (num == 0x1FF)
        {
            sudoku[row_index][i] = bitset;
        }
        if (num != 0x1FF && !(bitset_is_unique(num)))
        {
            unsigned int intersection = num & bitset;
            sudoku[row_index][i] = intersection;
            if (num != intersection) {change = true;} // there was a change
        }
    }
    return change;
}

bool eliminate_col(unsigned int sudoku[9][9], int col_index)
{
    unsigned int bitset = col_bitset(sudoku,col_index);

    bool change = false;

    for (int i = 0; i < 9; i++)
    {
        unsigned int num = sudoku[i][col_index];
        if (num == 0x1FF)
        {
            sudoku[i][col_index] = bitset;
        }
        if (num != 0x1FF && !(bitset_is_unique(num)))
        {
            unsigned int intersection = num & bitset;
            sudoku[i][col_index] = intersection;
            if (num != intersection) {change = true;}
        }
    }
    return change;
}



bool eliminate_box(unsigned int sudoku[9][9], int row_index, int col_index)
{
    unsigned int bitset = box_bitset(sudoku,row_index,col_index);
    bool change = false;
    for (int i = row_index; i < (row_index + 3); i++)
    {
        for (int j = col_index; j < (col_index + 3); j++)
        {
            unsigned int num = sudoku[i][j];
            if (num == 0x1FF)
            {
                sudoku[i][j] = bitset;
            }
            if (num != 0x1FF && !(bitset_is_unique(num)))
            {
                unsigned int intersection = num & bitset;
                sudoku[i][j] = intersection;
                if (num != intersection) {change = true;}
            }
        }
    }
    return change;
}

bool needs_solving(unsigned int sudoku[9][9])
{
    for (int c = 0; c < 9; c++)
    {
        for (int r = 0; r < 9; r++)
        {
            if (get_number_from_position(sudoku,r,c) == 0){return true;} // cell doesn't have unique value
        }
    }
    return false;
}

bool is_valid_row(unsigned int sudoku[9][9])
{
    unsigned int num = 0;
    unsigned int old_mask = 0;
    for (int rows = 0; rows < 9; rows++)
    {
        unsigned int mask = 0;
        for (int cols = 0; cols < 9; cols++)
        {
            num = sudoku[cols][rows];
            if (num != 0x1FF && bitset_is_unique(num))
            {
                old_mask = mask;
                mask = mask | num;
                if (old_mask == mask) {return false;} //there was no change - repeated num
            }
        }
    }
    return true;

}

bool is_valid_column(unsigned int sudoku[9][9])
{
    unsigned int num = 0;
    unsigned int old_mask = 0;
    for (int rows = 0; rows < 9; rows++)
    {
        unsigned int mask = 0;
        for (int cols = 0; cols < 9; cols++)
        {
            num = sudoku[rows][cols];
            if (num != 0x1FF && bitset_is_unique(num))
            {
                old_mask = mask;
                mask = mask | num;
                if (old_mask == mask) {return false;} // there was no change - repeated num
            }
        }
    }
    return true;
}

bool is_valid_square(unsigned int sudoku[9][9]) {
    unsigned num = 0;
    int x = 0;
    int y = 0;
    for (int i = 0; i < 9; i++)
    {
        unsigned int mask = 0;
        unsigned int old_mask = 0;
        for (int c = 0; c < 3; c++)
        {
            for (int r = 0; r < 3; r++)
            {
                num = sudoku[c + x][r + y];
                if (num != 0x1FF && bitset_is_unique(num))
                {
                    old_mask = mask;
                    mask = mask | num;
                    if (old_mask == mask) { return false; } // if the mask didn't change we added the same value -> not valid sudoku
                }
            }
        }
        if (x == 6)
        {
            x = 0;
            y += 3;
        }
        else
        {
            x += 3;
        }
    }
    return true;
}


bool is_valid(unsigned int sudoku[9][9])
{
   return(is_valid_square(sudoku) && is_valid_row(sudoku) && is_valid_column(sudoku));
}

bool solve(unsigned int sudoku[9][9])
{
    while((needs_solving(sudoku)) && (is_valid(sudoku))) // until the sudoku is solved or we have a conflict
    {
        int unchanged_rows = 0;
        int unchanged_cols = 0;
        int unchanged_boxes = 0;

        for (int r = 0; r < 9; r++) // row elimination
        {
            bool change_row = eliminate_row(sudoku, r);
            if (change_row == false)
            {
                unchanged_rows++;
            }
        }

        for (int c = 0; c < 9; c++) // column elimination
        {
            bool change_col = eliminate_col(sudoku, c);
            if (change_col == false)
            {
                unchanged_cols++;
            }
        }

        for (int r = 0; r < 9; r += 3) // box elimination
        {
            for (int c = 0; c < 9; c += 3)
            {

                bool change_box = eliminate_box(sudoku, r,c);
                if (change_box == false)
                {
                    unchanged_boxes++;
                }
            }
        }

        if (!(needs_solving(sudoku)) && is_valid(sudoku)){return true;} // sudoku was successfully solved
        if (unchanged_rows >= 9 && unchanged_boxes >= 9 && unchanged_cols >= 9) // if there was no elimination
                                                                                    // in whole sudoku -> sudoku is unsolvable
        {
            return false;
        }
    }

    return (!(needs_solving(sudoku)) && is_valid(sudoku));// sudoku is solved if needs_solving() is false
                                                        // sudoku has to be valid after solving

}


static void load_into_sudoku(unsigned int sudoku[9][9],int character,int rows, int cols)
{
    int mask = 1;
    if (character == '.' || character == '0') // dot
    {
        sudoku[rows][cols] = 0x1FF;
    }
    else
    {
        mask = mask << (character - 49);
        sudoku[rows][cols] = mask;
    }
}

bool load_line(unsigned int sudoku[9][9],int character)
{
    int count = 0;
    int rows = 0;
    int cols = 0;
    while (character != EOF && character != '\n')
    {
        if (character < '0' || character > '9')
        {
            return print_error(4);
        }

        load_into_sudoku(sudoku,character,rows,cols);
        count++;
        cols = count % 9;
        rows = count / 9;


        character = getchar();
        if (count == 81 && (character != EOF && character != '\n')) // line too long
        {
            return print_error(2);
        }
    }
    if (count < 81) //line too short
    {
        return print_error(1);
    }

    return true;
}

static int print_error(int error)
{
    switch (error)
    {
        case 1: // line too short
        fprintf(stderr,"failed to load - line too short\n");
        return false;

        case 2: // line too long
        fprintf(stderr,"failed to load - garbage at the end of file\n");
        return false;

        case 3: // not valid input character
        fprintf(stderr,"Unrecognized input format\n");
        return false;

        default:
        fprintf(stderr,"error\n");
        return false;

    }
}

bool count_separators(int separator_count,int cells_count )
{
    if (separator_count != 4 || cells_count != 9)
        {
            return print_error(4);
        }
    return true;
}

bool load_between_cells()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            int character = getchar();
            if (character != '=')
            {
                return print_error(4);
            }
        }

        int character = getchar();
        if (character != '+')
        {
            return print_error(4);
        }
    }
    return true;
}

int load_newline(int count)
{
    int character = getchar();
        if (character == '\n')
        {
            if (count < 3)
            {
                count++;
                return count;
            }
            else
            { return -1; }
        }
        else // not a newline - error
        {
            print_error(4);
            return 0;
        }
}

bool load_table(unsigned int sudoku[9][9],int character)
{
    int rows = 0;
    int cols = 0;
    int count = 0;
    int cells_count = 0;
    int separator_count = 0;
    while (character != EOF )
    {
        if (character == '+') // between cells
        {
            separator_count++;
            if (!load_between_cells()) {return false;}


            count = load_newline(count);
            if (count == 0) {return false;}
            if (count == -1) {break;}
        }

        if (character == '|') // cells
        {
            cells_count++;
            for (int i = 0; i < 3; i++)
            {
                for(int j = 0; j < 7; j++)
                {
                    character = getchar();
                    if (j % 2 == 0 && character != ' ') // first should be whitespace
                    {
                        return print_error(4);
                    }
                    if ((character == '.') || ((character > '0') && (character <= '9')))
                    {
                        load_into_sudoku(sudoku,character,rows,cols);
                        if (cols == 8)
                        {
                            cols = 0;
                            rows++;
                        }
                        else
                        {
                            cols++;
                        }
                    }
                    if (character == '!')
                    {
                        return print_error(4);
                    }

                }
                character = getchar();
                if (character != '|')
                {
                    return print_error(4);
                }

            }
        }
        character = getchar();

    }
    if (character == '\n' ) // if the cells/rows count doesn't match
    {
        return count_separators(separator_count,cells_count);
    }
    return true;

}

bool load(unsigned int sudoku[9][9])
{
    memset(sudoku, 0, 81*sizeof(unsigned int)); // initialization to 0
    unsigned int character = getchar();
    if (character == '+' || character == '\n') // table format
    {
        return(load_table(sudoku,character));
    }
    if ((character >= '0')  && (character <= '9') ) // line format
    {
        return (load_line(sudoku,character));
    }

    return print_error(3);
}

static void print_chars()
{
    printf("%s","+=======+=======+=======+\n");
}

static void print_cell_value(unsigned int sudoku[9][9],unsigned int num,int rows,int cols)
{
    if (!(bitset_is_unique(num))) // the cell doesn't have an assigned value
    {
    printf(". ");
    }

    if (bitset_is_unique(num) && num != 0)
    {
    unsigned int character = get_number_from_position(sudoku, rows, cols);
    printf("%d ", character);
    }

    if (num == 0) // non assignable cell
    {
    printf("%s","! ");
    }
}

void print(unsigned int sudoku[9][9])
{
    print_chars();
    for (int rows = 0; rows < 9; rows++)
    {
        if (rows > 0 && rows % 3 == 0)
        {
            print_chars();
        }
        printf("| ");
        for (int cols = 0; cols < 9; cols++)
        {

            if (cols > 0 && cols % 3 == 0)
            {
                printf("| ");
            }
            unsigned int num = sudoku[rows][cols];
            print_cell_value(sudoku,num,rows,cols);

        }
        printf("|\n");
    }
    print_chars();

    return;
}

/* ************************************************************** *
 *                              Bonus                             *
 * ************************************************************** */

#ifdef BONUS_GENERATE
void generate(unsigned int sudoku[9][9])
{
    return; // todo
}
#endif

#ifdef BONUS_GENERIC_SOLVE
bool generic_solve(unsigned int sudoku[9][9])
{
    return false; // todo
}
#endif

/* ************************************************************** *
 *                 Advised auxiliary functions                   *
 * ************************************************************** */

/* TODO: comment-out #if 0 and correspoding endif to implement */

//#if 0
/**
 * @brief Compute the bitset of all done numbers in the box.
 *
 * You might like a similar function for row and for column.
 *
 * @param sudoku 2D array of digit bitsets
 * @param row_index of the top most row in box, one of 0, 3, 6
 * @param col_index of the left most column in box, one of 0, 3, 6
 */



static int row_bitset(unsigned int sudoku[9][9], int row_index)
{
    unsigned int bitset = 0x1FF;
    unsigned int mask = 0x1FF;
    for (int i = 0; i < 9; i++)
    {
        unsigned int num = sudoku[row_index][i];
        if (num != 0x1FF && bitset_is_unique(num))
        {
            num = ~num;
            num = num & mask;
            bitset = (bitset & num);
        }
    }
    return bitset;
}


static int get_number_from_position(unsigned int sudoku[9][9], int row, int col)
{
    unsigned int num = sudoku[row][col];
    if ((num & (num - 1)) != 0) // if the value is not unique (power of 2) the cell doesn't have assigned value
    {return 0;}
    int shift = 0;
    while(num > 0)
    {
        num = num >> 1;
        shift++;
    }
    return shift;
}


static int col_bitset(unsigned int sudoku[9][9], int col_index)
{
    unsigned int bitset = 0x1FF;
    unsigned int mask = 0x1FF;
    for (int i = 0; i < 9; i++)
    {
        unsigned int num = sudoku[i][col_index];
        if (num != 0x1FF && bitset_is_unique(num))
        {
            num = ~num;
            num = num & mask;
            bitset = (bitset & num);
        }
    }
    return bitset;
}

static int box_bitset(unsigned int sudoku[9][9], int row_index, int col_index)
{
    unsigned int bitset = 0x1FF;
    unsigned int mask = 0x1FF;
    for (int i = row_index; i < row_index + 3; i++)
    {
        for (int j = col_index; j < col_index + 3; j++)
        {
            unsigned int num = sudoku[i][j];
            if (num != 0x1FF && bitset_is_unique(num))
            {
                num = ~num;
                num = num & mask;
                bitset = (bitset & num);
            }
        }
    }
    return bitset;
}


bool bitset_is_unique(unsigned int original)
{
    if ((original & (original - 1)) != 0)  // (0b1000 & 0b0111 = 0, thus first num is power of 2)
    {return false;}
    return true;
}

#if 0
static int box_bitset(unsigned int sudoku[9][9], int row_index, int col_index)
{
    return 0;
}


/**
 * @brief Add number into bit set
 *
 * This function encapsulates a bit ands, ors and whatever
 * other bint operations, that would flood the toplevel code
 * with implementation details.
 *
 * @param original  contents of the 2D sudoku cell.
 * @param number    to be added to the set
 *
 * @return          new value of the cell with the number included
 */

static unsigned int bitset_add(unsigned int original, int number) {
    return 0;
}

/**
 * @brief  Drop number from bit set.
 *
 * For detailed description, see bitset_add.
 *
 * @param original  contents of the 2D sudoku cell.
 * @param number    to be dropped from the set
 *
 * @return          new value of the cell without the number included
 */
static unsigned int bitset_drop(unsigned int original, int number) {
    return 0;
}

/**
 * @brief  Check whether given number is present in the set.
 *
 * @param original  contents of the 2D sudoku cell.
 * @param query     number which should be checked for presence
 *
 * @return          true if set, false otherwise
 */
static bool bitset_is_set(unsigned int original, int query) {
	return false;
}

/**
 * @brief  Check whether given cell has a unique value assigned.
 *
 * @param original  bitset to check for single vs. multiple values.
 *
 * @return          true if set, false otherwise
 */
static bool bitset_is_unique(unsigned int original) {
	return false;
}

/**
 * @brief Return next number present in bit set.
 *
 * This function encapsulates a bit ands, ors and whatever
 * other bint operations, that would flood the toplevel code
 * with implementation details.
 *
 * @param original  contents of the 2D sudoku cell.
 * @param previous  last known number present, 0 for start
 *
 * @return          * next (higher) number than argument if such
                    such is present.
 *                  * -1 otherwise
 *
 * @note The value previous might not be in the bitset
 */
static int bitset_next(unsigned int bitset, int previous) {
    return 0;
}

#endif
