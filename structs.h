/** \file structs.h
	\brief defines the structs 
	\author Paolo Gastaldo

	Details.
*/

#ifndef STRUCTS_H 
#define STRUCTS_H

/*! \struct Poly
	\brief stores the coefficients of a polynomial

	coeffs[0] + coeffs[1]*x + coeffs[2]*x^2 + ......	
*/
typedef struct Poly {
	float* coeffs; 	/*a pointer to an array of the coefficients, starting from the bias value  */
	int degree; 	/* the number of elements in the array, and so the degree of the polinomial. */
} poly_s;

#endif