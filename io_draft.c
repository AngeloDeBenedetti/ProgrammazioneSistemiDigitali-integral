/*! @file io.c
	@brief Definitions of the functions declared in io.h 
	@author .....

	Details.
*/


#include "io.h" 

#define STRL  150

/*! @brief Opens a file in read-text mode
	@param filePath the path to the file
	@return the FILE* (NULL if something went wrong) 
 */
FILE* OpenFile(char* filePath) {
		
	FILE* fPtr;
	
	/* PUT YOUR CODE HERE */
	
	return fPtr;
		
} 

/*! @brief close a FILE*
	@param fPtr the FILE pointer
	@return 1 means that everyting is ok, -1 means that something went wrong 
*/
int CloseFile(FILE* fPtr) {