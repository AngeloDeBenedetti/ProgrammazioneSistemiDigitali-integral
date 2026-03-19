#ifndef _MATHF_
    #define _MATHF_

        /*! \brief computes the output value of a polynomial
            \param coeff coefficients of the polynomial (pointer to) 
            \param size length of the coeff array 
            \param in the input value 
            \return the output value
            
            the polynomial is structured as follows: coeff[0] + coeff[1]*x + ....
        */
        float Polynomial(float* coeff, int size, float in);

        /*! \brief numerical integration according to the rectangular rule 
            \param values points that set the equally spaced intervals (pointer to) 
            \param size length of the values array 
            \param stepsize the interval between two points 
            \param integ1 integral computed using as reference the first point of each interval 
            \param integ2 integral computed using as reference the second point of each interval	
        */
        void Rectangular(float* values, int size, float stepsize, float* integ1, float* integ2);

        /*! \brief numerical integration according to the trapezoidal rule 
            \param values points that set the equally spaced intervals (pointer to) 
            \param size length of the values array 
            \param stepsize the interval between two points 
            \return the computed integral  
        */
        float Trapezoidal(float* values, int size, float stepsize);
#endif

