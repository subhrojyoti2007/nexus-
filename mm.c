#include <stdint.h>
#include <stddef.h>
#define PAGE_SIZE 4096
#define MAX_PAGES  16384
extern char __free_ram[];
extern char __free_ram_end[];
static uint8_t page_used[MAX_PAGES];

void* alloc_page (void ) {
       for( uint32_t i = 0; i < MAX_PAGES ; i++ ) {
               if ( page_used[i] == 0 ) {
                       page_used[i] =1;
                       uint8_t* page = (uint8_t *) __free_ram + ( i * PAGE_SIZE );
                       for ( uint32_t j= 0; j < PAGE_SIZE ; j++ ) {
                              page[j] = 0;
                       }
                       return page; 
               }
       }
       return NULL;
}

void free_page ( void *ptr ) {
       uint32_t addr = ( uint32_t ) ptr;
       uint32_t start = ( uint32_t )__free_ram;
       uint32_t end = ( uint32_t )__free_ram_end;
       if ( addr < start || addr >= end ) {
             return ;
       }
       if (  ( addr - start ) % PAGE_SIZE != 0 ) {
             return ;
       }
       uint32_t index = ( addr - start ) / PAGE_SIZE ;
       if ( page_used[ index ] == 0 ) {
               return ;
       }
       page_used[ index ] =0;
}
