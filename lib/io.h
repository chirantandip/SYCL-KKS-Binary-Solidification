void vec2vtk2D(int iter, const std::string filename, std::vector<float> VECTOR){
    
    int totsize = MESH_Y*MESH_X ;
    std::string full_filename ;
    full_filename = "./out/" + filename + std::to_string(iter) + ".vtk" ;
    std::ofstream vtkfile(full_filename) ;
    
    vtkfile << "# vtk DataFile Version 1.0\nDATA_FIELDS\nASCII\nDATASET STRUCTURED_POINTS\n" ;
    vtkfile << "DIMENSIONS " << MESH_Y << " " << MESH_X << " " << 1 << "\n" ;
    vtkfile << "ORIGIN 0 0 0\n" ;
    vtkfile << "SPACING " << std::scientific << DY << " " << DX << " " << 0 << "\n" ;
    vtkfile << "POINT_DATA " << std::defaultfloat << totsize << "\n" ;
    vtkfile << "SCALARS FCC float 1\nLOOKUP_TABLE default\n" ;
    
    vtkfile.precision(2);
    
    std::for_each(std::begin(VECTOR), std::end(VECTOR),[&](float const& val){
        vtkfile << std::scientific << val << "\n" ;
    });
    vtkfile.close();
}

void vec2csv2D(int iter, const std::string filename, std::vector<float> VECTOR)
{
    std::string full_filename ;
    full_filename = "./out/" + filename + std::to_string(iter) + ".csv" ;
    std::ofstream csvfile(full_filename) ;

    for (int y = 0 ; y<MESH_Y ; y++ ){
        for (int x = 0 ; x<MESH_X ; x++ ){
            csvfile << std::scientific <<  VECTOR.at(y*MESH_X + x) ; 
            if ( x != (MESH_X -1) ){
                csvfile << "," ;
            }
        }
        if ( y != (MESH_Y -1) ){
            csvfile << "\n" ;
        }
    }
    csvfile.close() ;
}


float get_exec_time(sycl::event event1)
{
    float end = event1.get_profiling_info<sycl::info::event_profiling::command_end>();
    float start = event1.get_profiling_info<sycl::info::event_profiling::command_start>();
    return (end-start)/1.0e9 ;
    
}

void print_constants(){ 
    std::cout << "EE            =\t"<<  std::scientific << EE << "\n";
    std::cout << "W             =\t"<< std::scientific << W << "\n";  
    std::cout << "1/sqrt(W)     =\t"<< std::scientific << 1/sycl::sqrt(2.0*W) << "\n";
    std::cout << "DT*Dliq/(DXDY)=\t"<< std::scientific << DT*DIFFUSIVITY_LIQ/(DX*DX) << ",\n";
    std::cout << "DT*Dth/(DXDY) =\t"<< std::scientific << DT*THERMAL_DIFFUSIVITY/(DX*DX) << ",\n";
    std::cout << "fL,             fS,              mu,          zeta,        mobility        DT*M/(DX*DY)\n" ;
    for(float x = 0.0 ; x <= 1.0 ; x += 0.1){

        std::cout << std::scientific << GEL (870, x)  << ", "; 
        std::cout << std::scientific << GES (870, x)  << ", "; 
        std::cout << std::scientific << dGEL(870, x) << ", "; 
        float zeta = (x-1.0)*(x-1.0)*ddGEL(870,x)/(DIFFUSIVITY_LIQ*MOLAR_VOLUME) ; 
        std::cout << std::scientific << zeta << ", ";
        float A22   = 47.0/90.0 ;
        float mobility = W/(3.0*EE*A22*zeta) ;
        std::cout << std::scientific << mobility  << ", ";
        std::cout << std::scientific << DT*mobility/(DX*DX) << ",\n";
    }
}