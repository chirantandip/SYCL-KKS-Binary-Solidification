std::string RUN_ID = "SMALL_" ;
int constexpr ITERATIONS     = 2000 ;
int constexpr SAVE_FREQUENCY = 200 ;

float constexpr MESH_X = MESHSIZE ;
float constexpr MESH_Y = MESH_X ;
float constexpr MESH_Z = 1 ;
sycl::range<2> DATA_ALLOCATION_RANGE(MESH_Y, MESH_X) ;
sycl::range<2> STENCIL_RANGE(MESH_Y-4, MESH_X-4);

// Phase constants
float constexpr LIQUID = 0.0 ; 
float constexpr SOLID  = 1.0 ;

namespace VAR
{
    float constexpr DX = 0.066; 
    float constexpr DY = DX ;
    float constexpr DZ = DX ; 
    float constexpr DT = 1e-4 ;

    float constexpr LIMIT_ZERO = 1.0e-8 ;

    float constexpr EPS4 = -0.1 ;
    float constexpr EE   =  0.093 ; 
    float constexpr W    =  100 ;

    float constexpr DIFFUSIVITY_LIQ = 1.0;
    float constexpr DIFFUSIVITY_SOL = 0.1;
    float constexpr MOLAR_VOLUME    = 1/W ;
    
    float constexpr TEMP_MELT  = 933.6 ;
    float constexpr TEMP_SOLID = TEMP_MELT - 10  ; 
    float constexpr TEMP_LIQ   = TEMP_MELT - 5;

    float constexpr THERMAL_DIFFUSIVITY = 1.2 ;
    float constexpr LATENT_HEAT_SLD     = 10 ; 

    float constexpr ENERGY0 = 8.314*TEMP_MELT ; 
    float constexpr SCALE_G = 1.0/(ENERGY0) ;

    // Guess solute concentrations
    float constexpr GUESS_X1s  = 0.022 ;
    float constexpr GUESS_X1l = 0.055  ;
    // Initial solute concentrations
    float constexpr INIT_X1s  = 0.18 ;
    float constexpr INIT_X1l = 0.10 ; 

} // namespace VAR

