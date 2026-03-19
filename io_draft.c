#include<stdio.h>

/*! @file io.c
	@brief Definitions of the functions declared in io.h 
	@author Angelo De Benedetti

	Here are defined the functions that open and close the file, updating the polinomial. not very sure it's all going to work
*/


#include "io.h" 

#define STRL  150

/*! @brief Opens a file in read-text mode
	@param filePath the path to the file
	@return the FILE* (NULL if something went wrong) 
 */
FILE* OpenFile(char* filePath) {
	
    
    printf("Opening file Polynomial");
	FILE* fPtr = fopen(filePath, "w");
    if(fPtr == NULL)
    {
        printf("/nError opening the file!/n");
        return NULL;
    }
    else
    {
        
        return fPtr;
    }	
} 

/*! @brief close a FILE*
	@param fPtr the FILE pointer
	@return 1 means that everyting is ok, -1 means that something went wrong 
*/
int CloseFile(FILE* fPtr) {
    
printf("/nClosing file Polynomial/n");
    
if(fPtr != NULL){
    if(fclose (fPtr) != 0)
    {
        printf("error closing the file/n");
        return -1;
    }
}

return 1;

}

int ReadConfigFile(FILE* fPtr, poly_s* pf, float* xinf, float* xsup, int* intervals) {
	
	char str[STRL]; /*stringa che conterrà almeno la prima riga del file*/
	int rv;
	
	/*controllo che sia il file sia la polinomiale siano state processate correttamente*/
	if (fPtr == NULL) {
		printf("\n ReadConfigFile - ");
        printf("NULL File Pointer \n");
        return -1;
	}
	
	if (pf == NULL) {
		printf("\n ReadConfigFile - ");
        printf("NULL poly Pointer \n");
        return -1;
	}
	
	
	/*first line of the file: coefficients of the polynom, from lowest to highest*/
	if (fgets(str,STRL,fPtr) != NULL) { /*la funzione fgets legge una riga lunga massimo STRL-1 dal fìle fPtr e restituisce l'inizio del buffer*/
		str[strcspn(str, "\n")] = 0; /* removing end of line */
		/*qua dentro mi serve il codice che prenda la prima riga e traduca la polinomiale nella struct apposta*/
		float value=0;
		int offset=0; /*offset mi servirà a saltare fino al prossimo elemento*/
		int read_chars=0;

		while(sscanf(str + offset, "%f%n", &value, &read_chars) == 1)/*uso un ciclo while per iterare la funzioe di sscanf, che altrimenti non potrei usare*/
		{
			pf->coeffs = realloc(pf->coeffs, (pf->degree + 1) * sizeof(float));/*in questo modo alla prima it. creo spazio memoria, e dopo la allungo a piacimento*/
			pf->coeffs[pf->degree++]= value;/*l'incremento avviene dopo l'aggiornamento del valore*/
			offset += read_chars;/*l'offset mi servirà per passare al coefficiente successivo*/
		}/*ora la mia polinomiale dovrebbe essere salvata come struct*/
		
	}
	else {
		printf("\n ReadConfigFile - ");
        printf("unable to read\n");
        return -1;
	}
	
	/*second line of the file: interval of integration, a sto giro so quanti elementi avrò, due, per massimo e minimo*/
	if (fgets(str,STRL,fPtr) != NULL) { 
		str[strcspn(str, "\n")] = 0;
		sscanf(str, "%f %f", xinf, xsup);
	}
	/* suggestion: you may use sscanf to parse the line */
	
	/*third line of the file: number of subintervals, stessa cosa ma non posso accettare un float*/
	
	if (fgets(str,STRL,fPtr) != NULL) { 
		str[strcspn(str, "\n")] = 0;
		sscanf(str, "%i", intervals);
	}
	/* suggestion: you may use sscanf to parse the line */
	
	return 1; 

}

/*! @brief parses a string that contains the coefficents of the polynom
	@param pf pointer to Poly struct  
	@param str the string to be parsed
	@return 1 means that everyting is ok, -1 means that something went wrong 
*/
int ParseLine(poly_s* pf, char* str) {
	
	int ctr = 0;
	float* values = NULL; 
	char copy[STRL];
	
	if (str == NULL) {
		printf("\n ParseLine - ");
		printf("unable to read\n");
        return -1;
	}
	
	/* counting the number of coefficents (which is unknown) */
	strcpy(copy,str);
	char* token = strtok(copy," ");
	while (token != NULL) {
		ctr++;
		token = strtok(NULL," ");
	}
	
	/* allocating an array to store the coefficients */
	values = (float*)malloc(sizeof(float)*ctr);
	if (values == NULL) {
		printf("\n ParseLine - ");
		printf("\n cannot allocate memory\n");
		return -1;
	}
	
	/* reading again the coefficients to store them in the array */
	ctr = 0;
	strcpy(copy,str);
	token = strtok(copy," ");
	while (token != NULL) {
		values[ctr] = atof(token);
		ctr++;
		token = strtok(NULL," ");
	}
	
	/* updating pf */
	pf->coeffs = values; 
	pf->degree = ctr;
		
	
	return 1;
}