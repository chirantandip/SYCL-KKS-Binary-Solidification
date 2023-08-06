namespace GESOLVERS
{
    void cScL_NRsolver_kernel(sycl::id<2> idyx,
                        sycl::accessor<float,2> PHASE_IN,
                        sycl::accessor<float,2> C1,
                        sycl::accessor<float,2> CONC_SOL,
                        sycl::accessor<float,2> CONC_LIQ,
                        sycl::accessor<float,2> TEMP_IN) ;
    
} // namespace GESOLVERS

void GESOLVERS::cScL_NRsolver_kernel(sycl::id<2> idyx,
                        sycl::accessor<float,2> PHASE_IN,
                        sycl::accessor<float,2> C1,
                        sycl::accessor<float,2> CONC_SOL,
                        sycl::accessor<float,2> CONC_LIQ,
                        sycl::accessor<float,2> TEMP_IN)
{
    // get global IDs
    int y = idyx[0];
    int x = idyx[1];
    // Temperature
    float temperature = TEMP_IN[y][x] ;
    // Phase field value
    float phi = PHASE_IN[y][x] ;
    // can define an inline h function outside
    float h_phi = phi;
    // SOLUTECONC of solute 1 in liquid form
    float x1l_n = CONC_LIQ[y][x] ;
    float x1s_n = CONC_SOL[y][x] ;
    // SOLUTECONC of solute 1 = hrC1S + (1-hr)C1L
    float x1_n = C1[y][x] ;

    // Some variables for calculation
    // the $x1l_{n+1}$ and $x1s_{n+1}$
    float x1l_np = 1e4, x1s_np = 1e4 ;
    // remember we are minimizing f^2 not f
    // the functions u are trying to minimize $f1^2$ and $f2^2$
    float f1 = 0.0, f2 = 0.0, f1_sq = 0.0, f2_sq = 0.0 ;
    // the jacobian variables
    float J_11 = 0.0, J_12 = 0.0, J_21 = 0.0, J_22 = 0.0 ;
    // the jacobian determinant
    float det_Jac = 0.0 ;
    // the inverse jacobian variables
    float Inv_J_11 = 0.0, Inv_J_12 = 0.0, Inv_J_21 = 0.0, Inv_J_22 = 0.0 ;

    // float ER = GAS_CONSTANT_R*TEMP_LIQUIDUS ;
    int count = 0 ;
    float dGLiq_dx1l = 0.0, dGSol_dx1s = 0.0, ddGLiq_dx1ldx1l = 0.0, ddGSol_dx1sdx1s = 0.0 , error_l = 1e5, error_s = 1e5 ;

    do{
        count += 1 ;

        dGLiq_dx1l = dGEL(temperature, x1l_n) ;
        dGSol_dx1s = dGES(temperature, x1s_n) ;
        
        f1 = dGLiq_dx1l - dGSol_dx1s ;
        f2 = h_phi*x1s_n + (1.0-h_phi)*x1s_n - x1_n;
        //f2 = dGLiq_dx1l - ((GEL(temperature,x1l_n)-GES(temperature,x1s_n))/(x1l_n - x1s_n)) ;
        
        ddGLiq_dx1ldx1l = ddGEL(temperature, x1l_n) ;
        ddGSol_dx1sdx1s = ddGES(temperature, x1s_n) ;
        
        J_11 = (ddGLiq_dx1ldx1l) ;
        J_12 = -(ddGSol_dx1sdx1s) ;
        J_21 = (1.0- h_phi);
        J_22 = (h_phi);

        det_Jac = J_11*J_22 - J_12*J_21 ;
        
        Inv_J_11 = J_22/det_Jac ;
        Inv_J_12 = -J_12/det_Jac ;
        Inv_J_21 = -J_21/det_Jac ;
        Inv_J_22 = J_11/det_Jac ;

        x1l_np = x1l_n - (Inv_J_11*f1 + Inv_J_12*f2) ;
        x1s_np = x1s_n - (Inv_J_21*f1 + Inv_J_22*f2) ;
        
        // can define an inline error function outsize
        error_l = fabs(x1l_np - x1l_n) ;
        error_s = fabs(x1s_np - x1s_n) ;
        
        // now swap the x_n with x_np and continue the iteration
        x1l_n  = x1l_np ; // < 0) ? 0 : (x1l_np > 1.0) ? 1.0 : x1l_np ; ;
        x1s_n  = x1s_np ; // < 0) ? 0 : (x1s_np > 1.0) ? 1.0 : x1s_np ; ;
        
        x1l_np = 1e4 ;
        x1s_np = 1e4 ;

    }while( (count < 20 ) || ((error_l > 1e-6) && (error_s > 1e-6))) ;

    //float M = 1e-4 ;
    //CONC_LIQ[y][x] = (x1l_n < M) ? M : (x1l_n > (1.0 -M)) ? (1.0 -M) : x1l_n ;
    //CONC_SOL[y][x] = (x1s_n < M) ? M : (x1s_n > (1.0 -M)) ? (1.0 -M) : x1s_n ;
    CONC_LIQ[y][x] =  x1l_n ;
    CONC_SOL[y][x] =  x1s_n ;
}