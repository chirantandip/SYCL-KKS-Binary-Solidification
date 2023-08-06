namespace ITERATE
{

inline void find_cScL(
    sycl::queue Q,
    sycl::buffer<float,SYS_DIM> PHASE_BUFF,
    sycl::buffer<float,SYS_DIM> C1_BUFF,
    sycl::buffer<float,SYS_DIM> CONC_SOL_BUFF,
    sycl::buffer<float,SYS_DIM> CONC_LIQ_BUFF)
{

    Q.submit([&](sycl::handler& h){
        sycl::accessor PHASE0 {PHASE_BUFF,h} ;
        sycl::accessor C1L {CONC_LIQ_BUFF,h} ;
        sycl::accessor C1S {CONC_SOL_BUFF,h} ;
        //sycl::accessor TEMP {temp_buff,h} ;
        sycl::accessor CONC0 {C1_BUFF, h} ; 
        h.parallel_for(STENCIL_RANGE,[=](sycl::id<SYS_DIM> ID){
            //GESOLVERS::cScL_NRsolver_kernel(ID,PHASE0,CONC0,C1S,C1L);
        });// End of parallel for
    }).wait();// end of queue .submit

}


inline void find_eps(
    sycl::queue Q,
    sycl::buffer<float,SYS_DIM> PHASE_BUFF1,
    sycl::buffer<float,SYS_DIM> PHASE_BUFF2)
{

    Q.submit([&](sycl::handler& h){
        sycl::accessor PHASE0 {PHASE_BUFF1,h} ;
        sycl::accessor PHASE1 {PHASE_BUFF2,h} ;
        h.parallel_for(STENCIL_RANGE,[=](sycl::id<SYS_DIM> ID){
            // Index variables
            int y,x ;
            y = ID[0] +2;
            x = ID[1] +2;

            float an = OP::anisotropy_function(PHASE0,y,x) ;

            PHASE1[y][x] = an ;
        });// End of parallel for
    }).wait();// end of queue .submit

}


inline void aniso_KKS(
    sycl::queue Q,
    sycl::buffer<float,SYS_DIM> PHASE_BUFF1,
    sycl::buffer<float,SYS_DIM> PHASE_BUFF2,
    sycl::buffer<float,SYS_DIM> CONC_BUFF1,
    sycl::buffer<float,SYS_DIM> CONC_BUFF2,
    sycl::buffer<float,SYS_DIM> CONC_SOL_BUFF,
    sycl::buffer<float,SYS_DIM> CONC_LIQ_BUFF,
    sycl::buffer<float,SYS_DIM> TEMP_IN,
    sycl::buffer<float,SYS_DIM> TEMP_OUT)
{
    // solve for Cs and Cl
    Q.submit([&](sycl::handler& h){
        sycl::accessor PHASE0 {PHASE_BUFF1,h} ;
        sycl::accessor C1L {CONC_LIQ_BUFF,h} ;
        sycl::accessor C1S {CONC_SOL_BUFF,h} ;
        sycl::accessor TEMP {TEMP_IN,h} ;
        sycl::accessor CONC0 {CONC_BUFF1, h} ; 
        h.parallel_for(DATA_ALLOCATION_RANGE,[=](sycl::id<SYS_DIM> ID){
            GESOLVERS::cScL_NRsolver_kernel(ID,PHASE0,CONC0,C1S,C1L,TEMP);
        });// End of parallel for
    }).wait();// end of queue .submit

    Q.submit([&](sycl::handler& h){
        sycl::accessor PHASE0 {PHASE_BUFF1,h} ;
        sycl::accessor PHASE1 {PHASE_BUFF2,h, sycl::no_init} ;
        sycl::accessor C1L {CONC_LIQ_BUFF,h} ;
        sycl::accessor C1S {CONC_SOL_BUFF,h} ;
        sycl::accessor TEMP0 {TEMP_IN,h} ;
        sycl::accessor TEMP1 {TEMP_OUT,h} ;

        h.parallel_for(STENCIL_RANGE,[=](sycl::id<SYS_DIM> ID){
            KKS::phase_aniso_kernel(ID,PHASE0, C1S, C1L, PHASE1,TEMP0,TEMP1) ;
        });// End of parallel for
    }).wait();// end of queue .submit


    Q.submit([&](sycl::handler& h){
        sycl::accessor PHASE0 {PHASE_BUFF1,h} ;
        sycl::accessor PHASE1 {PHASE_BUFF2,h} ;
        sycl::accessor C1S {CONC_SOL_BUFF,h} ;
        sycl::accessor C1L {CONC_LIQ_BUFF,h} ;
        //sycl::accessor TEMP {temp_buff,h} ;
        sycl::accessor CONC0 {CONC_BUFF1, h} ; 
        sycl::accessor CONC1 {CONC_BUFF2, h,sycl::no_init} ;
        h.parallel_for(STENCIL_RANGE,[=](sycl::id<SYS_DIM> ID){
            KKS::concentration_kernel(ID,PHASE0,PHASE1, C1S, C1L, CONC0, CONC1) ;
        });// End of parallel for
    }).wait();// end of queue .submit

/*
    Q.submit([&](sycl::handler& h){
        sycl::accessor PHASE1 {PHASE_BUFF2,h} ;
        //sycl::accessor TEMP {temp_buff,h} ;
        sycl::accessor CONC1 {CONC_BUFF2, h} ;
        h.parallel_for(STENCIL_RANGE,[=](sycl::id<SYS_DIM> ID){
            KKS::BC_kernel(ID,PHASE1,CONC1) ;
        });// End of parallel for
    }).wait();// end of queue .submit
*/

}


} // namespace ITER


