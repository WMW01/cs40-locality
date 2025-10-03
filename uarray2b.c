#include <stdlib.h>
#include "uarray.h"
#include "uarray2.h"
#include <assert.h>
#include <stdlib.h>
#include "uarray2b.h"
#include <math.h>

#define T UArray2b_T

struct T {
        int width;
        int height;
        int size;
        int blocksize;
        UArray2_T  blocks; 
}; 

T UArray2b_new(int width, int height, int size, int blocksize)
{
        assert(blocksize >= 1); 
        assert(width >= 0);
        assert(height >= 0);
        assert(size > 0);

        T array2b = malloc(sizeof(*array2b)); 
        assert(array2b != NULL); 

        array2b -> width = width;
        array2b -> height = height;
        array2b -> size = size; 

        UArray_T one_block = UArray_new((blocksize * blocksize), size);
        //assert(one_block != NULL);

        int w_quotient = width / blocksize; 
        int w_remainder = width % blocksize;
        int h_quotient = height / blocksize;
        int h_remainder = height % blocksize; 

        if ((w_remainder == 0) && (h_remainder == 0)) {
                array2b -> blocks = UArray2_new(w_quotient, 
                                                h_quotient, 
                                                sizeof(one_block));
        } else if ((w_remainder == 0) && (h_remainder != 0)) {
                array2b -> blocks = UArray2_new(w_quotient, 
                                                h_quotient + 1, 
                                                sizeof(one_block)); 
        } else if ((w_remainder != 0) && (h_remainder == 0)) {
                array2b -> blocks = UArray2_new(w_quotient + 1,
                                                h_quotient,
                                                sizeof(one_block));
        } else if ((w_remainder != 0) && (h_remainder != 0)) {
                array2b -> blocks = UArray2_new (w_quotient + 1,
                                                h_quotient + 1,
                                                sizeof(one_block));
        }

        return array2b; 
}

/*T UArray2b_new_64K_block(int width, int height, int size)
{       
        assert(width >= 0);
        assert(height >= 0);
        assert(size > 0); 
        int blocksize;

        if (size > (64 * 1024)) {
                blocksize = 1; 
        } else {
                blocksize = (int) sqrt((64 * 1024) / size); 
        }

        T array2b = UArray2b_new(width, height, size, blocksize);
        return array2b; 
}*/

/*void UArray2b_free(T *array2b)
{       
        assert(array2b != NULL);
        assert(*array2b != NULL);
        UArray2_T all_blocks = (*array2b) -> blocks;
        int block_width = UArray2_width(all_blocks);
        int block_height = UArray2_height(all_blocks);
        for (int r = 0; r < block_height; ++r) {
                for (int c = 0; c < block_width; ++c) {
                        UArray_T *one_block = (UArray_T*) UArray2_at(all_blocks,
                                                                   c, r); 
                        UArray_free(one_block);  
                }
        }

        UArray2_free(&all_blocks);
        free(*array2b);        
}*/

/*void *UArray2b_at(T array2b, int column, int row)
{
        assert(array2b != NULL); 
        assert(column < (array2b -> width));
        assert(row < (array2b -> height)); 
        int blocksize = array2b -> blocksize
        UArray_T* the_block = (UArray_T*) UArray2_at(array2b -> blocks,
                                                   (column / blocksize),
                                                   (row / blocksize));
        void* the_cell = UArray_at(*the_block, 
                        (blocksize * (column % blocksize) + (row % blocksize))); 
        return the_cell; 
}*/

/*void UArray2b_map(T array2b, void apply(int col, int row, T array2b,
                                        void *elem, void *cl),
                                        void *cl)
{       
        assert(array2b ! = NULL);
        assert(apply != NULL); 
        int width = array2b -> width;
        int height = array2b -> height; 
        int w_quotient = width / blocksize;
        int w_remainder = width % blocksize;
        int h_quotient = height / blocksize;
        int h_remainder = height % blocksize;
        int last_block_width = w_quotient + w_remainder - 1;
        int last_block_height = h_quotient + h_remainder - 1; 

        for (int row = 0; row < height; row += blocksize) {
                for (int col = 0; col < width; col += blocksize) {
                        int b_col = col / blocksize;
                        int b_row = row / blocksize; 
                        UArray_T* the_block = (UArray_T*) UArray2_at(
                                                          array2b -> block,
                                                          b_col, b_row); 
                        if ((b_col < last_block_width) && (b_row < last_block_height)){
                                
                                for (int indx = 0; indx < blocksize * blocksize; ++ indx) {
                                        void *the_cell = UArray_at(*the_block, indx);
                                        int i = (indx / blocksize) + blocksize * b_col;
                                        int j = (indx % blocksize) + blocksize * b_row;
                                        apply(i, j, array2b, element, cl);
                                }

                        } else if ((b_col== last_block_width) && (b_row < last_block_height)) {

                               for (int indx = 0; indx < ((width - col) * blockszie; ++indx)) {
                                        void *the_cell = UArray_at(*the_block, indx);
                                        int i = (indx / blockszie) + blocksize * b_col;
                                        int j + (indx % blocksize) + blocksize * b_row; 
                                        apply(i, j, array2b, element, cl); 
                               } 
                        } else if ((b_col < last_block_width) && (b_row == last_block_height)) {

                                for (int indx = 0; indx < ((height - row) * blocksize; ++ indx)) {
                                        int i = (indx / blockszie) + blocksize * b_col;
                                        int j + (indx % blocksize) + blocksize * b_row; 
                                        apply(i, j, array2b, element, cl); 
                                }
                        } else if ((b_col == num_block_width) && (row_b < num_block_height)) {

                                for (int indx = 0; indx = ((height - row) * (width - col)); ++ indx) {
                                        void *the_cell = UArray_at(*the_block, indx);
                                        void *the_cell = UArray_at(*the_block, indx);
                                        int i = (indx / blockszie) + blocksize * b_col;
                                        int j + (indx % blocksize) + blocksize * b_row; 
                                        apply(i, j, array2b, element, cl); 
                                }
                        }

                }
        }
        
        assert(array2b != NULL);
        assert(apply != NULL);
        int blocksize = array2b -> blocksize;
        int height = array2b -> height;
        int width = array2b -> width; 
        int w_quotient = width / blocksize;
        int w_remainder = width % blocksize;
        int h_quotient = height / blocksize;
        int h_remainder = height % blocksize;

        if ((w_quotient == 0) && (h_remainder == 0)) {
                for (int col_b = 0; col_b < w_quotient; ++col_b) {
                        for (int row_b = 0; row_b < h_quotient; ++row_b) {
                                UArray_T* the_block = (UArray_T *) Uarray2_at(
                                                              array2b -> blocks,
                                                              col_b, row_b);
                                for (int i = 0; i < (blocksize * blocksize); ++i) {
                                        void *elem = UArray_at(*the_block, i);
                                        col = i / blocksize;
                                        row = i % blocksize; 
                                        apply (col, row, array2b, elem, cl);                                        
                                }
                        }
                }
        }
        
        UArray_T *the_block = (UArray_T*) UArray2_at(array2b -> blocks,
                                                     (column / blocksize),
                                                     (row / blocksize)); 
        
}*/


