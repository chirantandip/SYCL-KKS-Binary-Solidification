namespace KKS{

/**
 * The 2D Functions
*/
inline void phase_aniso_kernel(sycl::id<2> idyx,
                        sycl::accessor<float,2> PHASE_IN,
                        sycl::accessor<float,2> CONC_SOL,
                        sycl::accessor<float,2> CONC_LIQ,
                        sycl::accessor<float,2> PHASE_OUT,
                        sycl::accessor<float,2> TEMP_IN,
                        sycl::accessor<float,2> TEMP_OUT) ;

inline void concentration_kernel(sycl::id<2> idyx,
                            sycl::accessor<float,2> PHASE_IN,
                            sycl::accessor<float,2> PHASE_OUT,
                            sycl::accessor<float,2> CONC_SOL,
                            sycl::accessor<float,2> CONC_LIQ,
                            sycl::accessor<float,2> CONC_IN,
                            sycl::accessor<float,2> CONC_OUT) ;


inline void BC_kernel(sycl::id<2> idyx,
                            sycl::accessor<float,2> PHASE_OUT,
                            sycl::accessor<float,2> CONC_OUT) ;
}