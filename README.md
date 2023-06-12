# Theory

## Phase Evolution

Constants :
* $\epsilon_0$
* $M_0$
* $W$
* $a_2$
* $D^L$

The Phase field evolution equation is given by ;

$$
\frac{1}{M_{\phi}} \frac{\partial \phi}{\partial t}= \nabla .(\epsilon^2_{\phi}\nabla\phi) + Wg^{\prime}(\phi)+ h^\prime(\phi)[ f^L(c_L) - f^S(c_S) - (c_L - c_S)f^L_{c_L}(c_L)  ] 
$$

* The first RHS term can be expanded as :

$$
\nabla .(\epsilon^2_{\phi}\nabla\phi)= \epsilon^2_{\phi} \nabla^2\phi  + (\nabla \phi).(2\epsilon_{\phi}\nabla\epsilon_{\phi})
$$

* The phase field mobility is given as : 

$$
M_{0\phi} = \frac{W}{3 \cdot \epsilon_\phi^2 \cdot a_2 \cdot \zeta}\hspace{1cm} : \zeta = (x_l-x_s)D^L_{11}\frac{\partial^2 f^L}{\partial c_L^2}(x_l-x_s)
$$

## Anisotropy
Anisotropy is captured via anisotropy function :

$$
aniso(\phi) = (1-3\epsilon_4)\left( 1+ \frac{4\epsilon_4}{1-3\epsilon_4}\frac{ \phi_x^4 + \phi_y^4 + \phi_z^4}{ |\nabla\phi|^4 } \right)
$$

The anisotropic **epsilon** is given as : 

$$
\epsilon(\hat{\eta}) = \epsilon_0 * aniso(\phi)
$$

And anisotropic **mobility** is given as : 

$$
M_{\phi}(\hat{\eta}) = M_{0\phi} * aniso(\phi)
$$

the anisotropic laplacian : 


## Concentration evolution

Constants :
* $\epsilon_0$
* $W$
* $D^L$

The concentration field evolution equation is given by ;

$$
\frac{\partial c_1}{\partial t} = \nabla .( [1-h_d(\phi)]D_{11}^L\nabla c_{1L})+ \nabla . ( \frac{\epsilon_{\phi}}{\sqrt{2W}}(c_{iL} - c_{iS})\frac{\partial \phi}{\partial t}\frac{\nabla \phi}{|\nabla \phi|})
$$

rewrite the equation as : 

$$
\frac{\partial c_1}{\partial t} = \nabla .( D_\phi \nabla c_{1} )+K \nabla . ( \epsilon_{\phi} * c_{LS} * \dot{\phi} * \hat{n}_{\phi} )
$$

1. The first term (1) is expanded as follows : 

$$
\nabla .( D_\phi\nabla c_{1}) = D_\phi\nabla^2c_{1} + (\nabla D_\phi).(\nabla c_{1})
$$

2. The second term (2) is expanded as : 

$$
K \nabla . \left( ( \epsilon_{\phi} c_{LS}  \dot{\phi} )* \hat{n}_{\phi} \right) = (\epsilon_{\phi} * c_{LS} * \dot{\phi} ) \nabla . \hat{n}_{\phi}+  \hat{n}_{\phi} . \nabla (\epsilon_{\phi} * c_{LS} * \dot{\phi})
$$

- The second term (2.2) is :

$$
\hat{n}_{\phi} . \nabla (\epsilon_{\phi} * c_{LS} * \dot{\phi})= \hat{n}_{\phi}  . \left( c_{LS} \dot{\phi}\nabla \epsilon_{\phi} + \epsilon_{\phi} c_{LS} \nabla \dot{\phi}+ \epsilon_{\phi} \dot{\phi} \nabla c_{LS} \right)
$$
