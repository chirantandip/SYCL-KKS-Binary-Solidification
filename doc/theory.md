## Phase Evolution
The Phase field evolution equation is given by ;
$$
\frac{1}{M_{\phi}} \frac{\partial \phi}{\partial t}
= \nabla .(\epsilon^2_{\phi}\nabla\phi) 
+ h^\prime(\phi)[ f^L(c_L) - f^S(c_S) - (c_L - c_S)f^L_{c_L}(c_L)  ] 
+ Wg^{\prime}(\phi)
$$

The first term can be expanded as : 
$$
\nabla .(\epsilon^2_{\phi}\nabla\phi)
= \epsilon^2_{\phi} \nabla^2\phi  + (\nabla \phi).(2\epsilon_{\phi}\nabla\epsilon_{\phi})
$$





## Concentration evolution
$$
\frac{\partial c_1}{\partial t} 
= \nabla .( [1-h_d(\phi)]D_{11}^L\nabla c_{1L})
+ \nabla . ( \frac{\epsilon_{\phi}}{\sqrt{2W}}(c_{iL} - c_{iS})\frac{\partial \phi}{\partial t}\frac{\nabla \phi}{|\nabla \phi|})
$$
rewrite the equation as : 
$$
\frac{\partial c_1}{\partial t} 
= \nabla .( D(\phi)\nabla c_{1})
+ K \nabla . ( \epsilon_{\phi} * c_{LS} * \dot{\phi} * \hat{n}_{\phi} )
$$
1. The first term (1) is expanded as follows : 
$$
\nabla .( D(\phi)\nabla c_{1})
 = D(\phi)\nabla^2c_{1} + [\nabla D(\phi)].[\nabla c_{1}]
$$
2. The second term (2) is expanded as : 
$$
K \nabla . [ ( \epsilon_{\phi} * c_{LS} * \dot{\phi} )* \hat{n}_{\phi} ]
= (\epsilon_{\phi} * c_{LS} * \dot{\phi} )\nabla . \hat{n}_{\phi}
+  \hat{n}_{\phi} . \nabla (\epsilon_{\phi} * c_{LS} * \dot{\phi})
$$
- The first term (2.1) here is simply :
$$
(\epsilon_{\phi} * c_{LS} * \dot{\phi} )\nabla . \hat{n}_{\phi} = (\epsilon_{\phi} * c_{LS} * \dot{\phi} )\frac{\nabla^2\phi}{|\nabla \phi|}
$$
- and the second term (2.2) is :
$$
\hat{n}_{\phi} . \nabla (\epsilon_{\phi} * c_{LS} * \dot{\phi})
= [\hat{n}_{\phi} ] . [
c_{LS} \dot{\phi}\nabla \epsilon_{\phi} 
+ \epsilon_{\phi} c_{LS} \nabla \dot{\phi}
+ \epsilon_{\phi} \dot{\phi} \nabla c_{LS}
] 
$$