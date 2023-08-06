namespace OP{

static inline float dot_product(sycl::float2 F1, sycl::float2 F2){
    return F1[0]*F2[0] + F1[1]*F2[1] ;
}

static inline sycl::float2 gradient(sycl::accessor<float,2> FIELD, int y, int x){
    sycl::float2 grad ;
    grad[0] = ( FIELD[y+1][x] - FIELD[y-1][x] )/DY ;
    grad[1] = ( FIELD[y][x+1] - FIELD[y][x-1] )/DX ;
    return grad ;
}

static inline float laplacian(sycl::accessor<float,2> FIELD, int y, int x){
    float lap = 0.0 ;
    lap += FIELD[y][x+1] ;
    lap += FIELD[y][x-1] ;
    lap += FIELD[y+1][x] ;
    lap += FIELD[y-1][x] ;
    lap += 4.0*FIELD[y+1][x+1] ;
    lap += 4.0*FIELD[y+1][x-1] ;
    lap += 4.0*FIELD[y-1][x+1] ;
    lap += 4.0*FIELD[y-1][x-1] ;
    lap -= 20.0*FIELD[y][x] ;
    return  lap/(DX*DX) ;
}

static inline float laplacian2(sycl::accessor<float,2> FIELD, int y, int x){
    float lap = 0.0 ;
    lap += FIELD[y][x+1] ;
    lap += FIELD[y][x-1] ;
    lap += FIELD[y+1][x] ;
    lap += FIELD[y-1][x] ;
    lap += FIELD[y+1][x+1] ;
    lap += FIELD[y+1][x-1] ;
    lap += FIELD[y-1][x+1] ;
    lap += FIELD[y-1][x-1] ;
    lap -= 8.0*FIELD[y][x] ;
    return  lap/(DX*DX) ;
}

static inline sycl::float2 normal_vector(sycl::accessor<float,2> FIELD, int y, int x){
    sycl::float2 nvec ;
    nvec[0] = ( FIELD[y+1][x] - FIELD[y-1][x] )/(2.0*DY) ;
    nvec[1] = ( FIELD[y][x+1] - FIELD[y][x-1] )/(2.0*DX) ;
    return nvec ;
}


static inline float anisotropy_function(sycl::accessor<float,2> FIELD, int y, int x){
    float dFdx, dFdy,grad2F, anisofun ;
    dFdx = (FIELD[y][x+1] - FIELD[y][x-1])/(2.0*DX) ;
    dFdy = (FIELD[y+1][x] - FIELD[y-1][x])/(2.0*DY) ;
    grad2F = dFdx*dFdx + dFdy*dFdy ;

    if(grad2F < 0.01 ){
        return 0.0 ;
    }else{
        anisofun  = ( dFdx*dFdx*dFdx*dFdx + dFdy*dFdy*dFdy*dFdy ) / (grad2F*grad2F) ;
        return anisofun;
    }
}


}