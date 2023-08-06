namespace init{

std::vector<float> center_radial(float FOREGROUND, float BACKGROUND)
{
    std::vector<float> VECTOR(DATA_ALLOCATION_RANGE.size());
    int radius   = (int)(MESH_X/8) ;\

    for(int index = 0; index < VECTOR.size() ; index++){
        int z,y,x ;
        x = index % (int)MESH_X ;
        y = (int) index / (MESH_X) ;
        z = (int) index / (MESH_Y*MESH_X) ;

        x -= (int) MESH_X/2 ;
        y -= (int) MESH_Y/2 ;
        z -= (int) std::floor(MESH_Z/2) ;

        VECTOR.at(index) = BACKGROUND ;
        if ( x*x + y*y + z*z < radius*radius ){
            VECTOR.at(index) = FOREGROUND ;
        }

    }
    return VECTOR ;
}

std::vector<float> constant(float INIT_CONC)
{
    std::vector<float> VECTOR(DATA_ALLOCATION_RANGE.size());
    std::fill(VECTOR.begin(), VECTOR.end(), INIT_CONC);
    return VECTOR;
}

}