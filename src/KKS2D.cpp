inline void KKS::phase_aniso_kernel(sycl::id<2> idyx,
                        sycl::accessor<float,2> PHASE_IN,
                        sycl::accessor<float,2> CONC_SOL,
                        sycl::accessor<float,2> CONC_LIQ,
                        sycl::accessor<float,2> PHASE_OUT,
                        sycl::accessor<float,2> TEMP_IN,
                        sycl::accessor<float,2> TEMP_OUT)
{
    // Index variables
    int y,x ;
    y = idyx[0] +2;
    x = idyx[1] +2;

    float A22   = 47.0/90.0 ;

    // Temperature & Concentration
    float temperature, xl, xs ;
    temperature = TEMP_IN[y][x] ;
    xl          = CONC_LIQ[y][x] ;
    xs          = CONC_SOL[y][x] ;

    // Thermodynamic variables
    float G_LIQUID, G_SOLID, mu ;
    G_LIQUID = GEL (temperature, xl) ; // /MOLAR_VOLUME ;
    G_SOLID  = GES (temperature, xs) ; // /MOLAR_VOLUME ;
    mu       = dGEL(temperature, xl); // /MOLAR_VOLUME ;

    // Find epsilon
    float epsilon_phi ;
    epsilon_phi = EE*OP::anisotropy_function(PHASE_IN,y,x) ;

    // Calculate mobility
    float mobility ,zeta  ;  
    zeta = (xl-xs)*(xl-xs)*ddGEL(temperature,xl)/(DIFFUSIVITY_LIQ*MOLAR_VOLUME);
    mobility = W/(3.0*EE*A22*zeta) ;
    //mobility = mobility < 1e-8 ? 1e-8 : mobility ;
    //mobility *= OP::anisotropy_function(PHASE_IN,y,x) ;

    // gradient of phase
    sycl::float2 grad_phi ;
    grad_phi = OP::gradient(PHASE_IN,y,x) ;

    // gradient of epsilon
    sycl::float2 grad_epsilon ;
    float eps1, eps2, eps3, eps4 ;
    eps1 = OP::anisotropy_function(PHASE_IN,y,x+1);
    eps2 = OP::anisotropy_function(PHASE_IN,y,x-1);
    eps3 = OP::anisotropy_function(PHASE_IN,y+1,x);
    eps4 = OP::anisotropy_function(PHASE_IN,y-1,x);

    grad_epsilon[0] = (eps3-eps4)/(2.0*DY) ;
    grad_epsilon[1] = (eps1-eps2)/(2.0*DX) ;
    grad_epsilon   *= EE ;

    // laplacian of phase
    float laplacian_phase ;
    laplacian_phase = OP::laplacian(PHASE_IN,y,x) ;

    // add all the terms to delta phase
    // Term1
    float phi, delta_phase ;
    phi          = PHASE_IN[y][x] ;
    delta_phase  = epsilon_phi*laplacian_phase ;
    delta_phase += 2.0*epsilon_phi*OP::dot_product(grad_phi, grad_epsilon) ;
    //Term2
    delta_phase -= W*(2.0*phi)*(1.0-phi)*(1-2.0*phi) ;
    //Term3
    delta_phase -= 30.0*phi*phi*(1.0-phi)*(1.0-phi)*( G_SOLID - G_LIQUID -(xs-xl)*mu) ;

    // Update PHASE_OUT
    float PHItp ;
    PHItp = phi + (DT * mobility * delta_phase) ;

    // Temperature evolution
    float t2 = OP::laplacian2(TEMP_IN,y,x) ;
    t2 *= DT*THERMAL_DIFFUSIVITY ; 
    t2 -= LATENT_HEAT_SLD*(PHItp - phi) ;
    TEMP_OUT[y][x] = temperature + t2 ;

    //PHASE_OUT[y][x] = (PHItp > 1.0) ? 1.0 : (PHItp < 0.0) ? 0.0 : PHItp ;
    PHASE_OUT[y][x] = PHItp;
}


inline void KKS::concentration_kernel(sycl::id<2> idyx,
                            sycl::accessor<float,2> PHASE_IN,
                            sycl::accessor<float,2> PHASE_OUT,
                            sycl::accessor<float,2> CONC_SOL,
                            sycl::accessor<float,2> CONC_LIQ,
                            sycl::accessor<float,2> CONC_IN,
                            sycl::accessor<float,2> CONC_OUT)
{

    // Index variables
    int y,x ;
    y = idyx[0] +2;
    x = idyx[1] +2;

    // term 1
    float laplacian_conc;
    laplacian_conc = OP::laplacian(CONC_LIQ,y,x) ;
 
    sycl::float2 grad_conc ;
    grad_conc = OP::gradient(CONC_LIQ,y,x) ;
    
    sycl::float2 grad_phi;
    grad_phi = OP::gradient(PHASE_IN,y,x);

    sycl::float2 grad_1mHphi ;
    grad_1mHphi = - grad_phi ;

    // Term1
    float term1 = 0.0 ;
    term1  += DIFFUSIVITY_LIQ* (1.0 - PHASE_IN[y][x])*laplacian_conc ;
    term1  += DIFFUSIVITY_SOL* PHASE_IN[y][x]        *laplacian_conc ;
    term1  += DIFFUSIVITY_LIQ* OP::dot_product(grad_1mHphi, grad_conc) ;
    term1  += DIFFUSIVITY_SOL* OP::dot_product(grad_phi,    grad_conc) ;


    // Term 2.1
    float epsilon_phi, cL_minus_cS, phase_dot, div_ncap ;
    epsilon_phi  = EE*OP::anisotropy_function(PHASE_IN,y,x);
    cL_minus_cS  = CONC_LIQ[y][x] - CONC_SOL[y][x] ;
    phase_dot    = (PHASE_OUT[y][x] - PHASE_IN[y][x])/DT ;
    // calculate div(n cap)
    sycl::float2 nx1, nx2, ny1, ny2 ;
    ny1 = OP::normal_vector(PHASE_IN,y+1,x) ;
    ny2 = OP::normal_vector(PHASE_IN,y-1,x) ;
    nx1 = OP::normal_vector(PHASE_IN,y,x+1) ;
    nx2 = OP::normal_vector(PHASE_IN,y,x-1) ;
    div_ncap  = (nx1[1] - nx2[1])/(2.0*DX) ;
    div_ncap += (ny1[0] - ny2[0])/(2.0*DY) ;
    // Term 2.1
    float term21 ;
    term21 = epsilon_phi*cL_minus_cS*phase_dot*div_ncap ;

    // Term 2.2 cL - cS
    sycl::float2 grad_cL_minus_cS, grad_cL, grad_cS;
    grad_cL = OP::gradient(CONC_LIQ,y,x) ;
    grad_cS = OP::gradient(CONC_SOL,y,x) ;
    grad_cL_minus_cS = (grad_cL - grad_cS);

    // Term 2.2 gradient of phi dot
    sycl::float2 grad_phi_dot ;
    sycl::float2 grad_phi2 ;
    grad_phi2    = OP::gradient(PHASE_OUT,y,x) ;
    grad_phi_dot =  (grad_phi2 - grad_phi)/DT ;

    // Term 2.2 grad eps_phi
    sycl::float2 grad_epsilon ;
    float eps1, eps2, eps3, eps4 ;
    eps1 = OP::anisotropy_function(PHASE_IN,y,x+1);
    eps2 = OP::anisotropy_function(PHASE_IN,y,x-1);
    eps3 = OP::anisotropy_function(PHASE_IN,y+1,x);
    eps4 = OP::anisotropy_function(PHASE_IN,y-1,x);
    grad_epsilon[0] = (eps3-eps4)/(2.0*DY) ;
    grad_epsilon[1] = (eps1-eps2)/(2.0*DX) ;

    // Term 2.2 rhs
    sycl::float2 term22rhs ;
    term22rhs  = epsilon_phi*cL_minus_cS      * grad_phi_dot     ;
    term22rhs += epsilon_phi*phase_dot        * grad_cL_minus_cS ;
    term22rhs += phase_dot*cL_minus_cS        * EE*grad_epsilon  ;
    // Term 2.2 normal vector
    sycl::float2 ncap ;
    ncap = OP::normal_vector(PHASE_IN,y,x) ;

    // Term 2
    float term22;
    term22 = OP::dot_product(ncap, term22rhs) ;

    // delta concentration
    float delta_conc ;
    delta_conc  = term1 + (term21 + term22)/sycl::sqrt(2.0*W) ;

    float out ;
    out = CONC_IN[y][x]  + DT*(delta_conc) ;
    
    //CONC_OUT[y][x] = out < 0.0 ? 0.0 : out > 1.0 ? 1.0 : out ; 
    CONC_OUT[y][x] = out ;
}


inline void KKS::BC_kernel(sycl::id<2> idyx,
                            sycl::accessor<float,2> PHASE_OUT,
                            sycl::accessor<float,2> CONC_OUT)
{
    // Index variables
    int y,x ;
    y = idyx[0] +2;
    x = idyx[1] +2;

    PHASE_OUT[0][x] = PHASE_OUT[MESH_Y-3][x] ;
    PHASE_OUT[1][x] = PHASE_OUT[MESH_Y-4][x] ;
    PHASE_OUT[MESH_Y-1][x] = PHASE_OUT[2][x] ;
    PHASE_OUT[MESH_Y-2][x] = PHASE_OUT[3][x] ;

    PHASE_OUT[y][0] = PHASE_OUT[y][MESH_X-3] ;
    PHASE_OUT[y][1] = PHASE_OUT[y][MESH_X-4] ;
    PHASE_OUT[y][MESH_X-1] = PHASE_OUT[y][2] ;
    PHASE_OUT[y][MESH_X-2] = PHASE_OUT[y][3] ;

    CONC_OUT[0][x] = CONC_OUT[MESH_Y-3][x] ;
    CONC_OUT[1][x] = CONC_OUT[MESH_Y-4][x] ;
    CONC_OUT[MESH_Y-1][x] = CONC_OUT[2][x] ;
    CONC_OUT[MESH_Y-2][x] = CONC_OUT[3][x] ;

    CONC_OUT[y][0] = CONC_OUT[y][MESH_X-3] ;
    CONC_OUT[y][1] = CONC_OUT[y][MESH_X-4] ;
    CONC_OUT[y][MESH_X-1] = CONC_OUT[y][2] ;
    CONC_OUT[y][MESH_X-2] = CONC_OUT[y][3] ;
}