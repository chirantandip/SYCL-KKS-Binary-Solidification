/**
 * A Generalized Microstructure Simulation Program
 */

#include <CL/sycl.hpp>
#include <oneapi/dpl/random>

#include <bits/stdc++.h>

#include "input.h"
#include "./src/global_variables.h"
using namespace VAR;
#include "./lib/init.h"
// #include "./gibbs/GLiq.h"
// #include "./gibbs/GLiq.c"
// #include "./gibbs/GSol.h"
// #include "./gibbs/GSol.c"
#include "./gibbs/G_v4.h"
#include "./src/GE_solvers.h"
#include "./lib/operators.h"
#include "./src/KKS.h"
#include "./src/KKS2D.cpp"
// #include "./src/KKS3D.cpp"
#include "./lib/iterate.h"
#include "./lib/io.h"

int main(int num_arg, char *arg_list[])
{
    std::cout << "main>> main function started!\n";

    print_constants() ;

    // initialize vectors
    std::vector<float> phase_vec0 = init::center_radial(SOLID, LIQUID);
    std::vector<float> phase_vec1 = init::center_radial(SOLID, LIQUID);
    std::vector<float> C1S_vec = init::constant(GUESS_X1s);
    std::vector<float> C1L_vec = init::constant(GUESS_X1l);
    std::vector<float> temp_vec0    = init::center_radial(TEMP_SOLID, TEMP_LIQ);
    std::vector<float> temp_vec1    = init::center_radial(TEMP_SOLID, TEMP_LIQ);
    std::vector<float> c1_vec0 = init::center_radial(INIT_X1s, INIT_X1l);
    std::vector<float> c1_vec1 = init::center_radial(INIT_X1s, INIT_X1l);

    vec2csv2D(0, "ph_" + RUN_ID, phase_vec0);
    vec2csv2D(0, "xs_" + RUN_ID, C1S_vec);
    vec2csv2D(0, "xl_" + RUN_ID, C1L_vec);
    vec2csv2D(0, "x1_" + RUN_ID, c1_vec0);
    std::cout << "main>> data vectors defined!\n";

    // begin SYCL block
    {
        sycl::buffer<float, SYS_DIM> phase_buff0(phase_vec0.data(), DATA_ALLOCATION_RANGE);
        sycl::buffer<float, SYS_DIM> phase_buff1(phase_vec1.data(), DATA_ALLOCATION_RANGE);
        sycl::buffer<float, SYS_DIM> C1L_buff(C1L_vec.data(), DATA_ALLOCATION_RANGE);
        sycl::buffer<float, SYS_DIM> C1S_buff(C1S_vec.data(), DATA_ALLOCATION_RANGE);
        sycl::buffer<float, SYS_DIM> temp_buff0    (temp_vec0.data(),   DATA_ALLOCATION_RANGE) ;
        sycl::buffer<float, SYS_DIM> temp_buff1    (temp_vec1.data(),   DATA_ALLOCATION_RANGE) ;
        sycl::buffer<float, SYS_DIM> C1_buff0(c1_vec0.data(), DATA_ALLOCATION_RANGE);
        sycl::buffer<float, SYS_DIM> C1_buff1(c1_vec1.data(), DATA_ALLOCATION_RANGE);
        std::cout << "main>> data buffers defined!\n";

        // get queues
        sycl::property_list queue_properties{sycl::property::queue::enable_profiling()};
        sycl::queue Q(sycl::cpu_selector_v, queue_properties);
        std::cout << "main>> Q initiated on device :\nmain>>   " << Q.get_device().get_info<sycl::info::device::name>() << "\n";

        // begin iterations
        for (int iter = 1; iter <= ITERATIONS; iter++)
        {
            std::cout << iter << ",";

            ITERATE::aniso_KKS(Q, phase_buff0, phase_buff1, C1_buff0, C1_buff1, C1S_buff, C1L_buff, temp_buff0, temp_buff1);
            ITERATE::aniso_KKS(Q, phase_buff1, phase_buff0, C1_buff1, C1_buff0, C1S_buff, C1L_buff, temp_buff1, temp_buff0);

        
        if(iter % SAVE_FREQUENCY == 0.0){
            vec2csv2D(iter, "ph_" + RUN_ID, phase_vec0);
            vec2csv2D(iter, "xs_" + RUN_ID, C1S_vec);
            vec2csv2D(iter, "xl_" + RUN_ID, C1L_vec);
            vec2csv2D(iter, "x1_" + RUN_ID, c1_vec0);
            vec2csv2D(iter, "T_"  + RUN_ID, temp_vec0);
        }
        } // End of iteration loop
        //std::cout << "\nmain>> loop ended\n";
        // ITERATE::find_eps(Q,phase_buff0, C1_buff0) ;
        // ITERATE::find_cScL(Q, phase_buff0, C1_buff0, C1S_buff, C1L_buff) ;
        std::cout << "\nmain>> SYCL BLOCK END\n";

        // Write output
        vec2csv2D(1, "ph_" + RUN_ID, phase_vec0);
        vec2csv2D(1, "xs_" + RUN_ID, C1S_vec);
        vec2csv2D(1, "xl_" + RUN_ID, C1L_vec);
        vec2csv2D(1, "x1_" + RUN_ID, c1_vec0);
        vec2csv2D(1, "T_" + RUN_ID, temp_vec0);
    } // End of SYCL Block

    return EXIT_SUCCESS;
}
// END OF MAIN FUNCTIONS