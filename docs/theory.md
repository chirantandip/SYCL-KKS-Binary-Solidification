# Theory

These are the equations of the model. The code does not follow them exactly;
the differences are listed in [code.md](code.md#known-issues).

| Symbol | Meaning |
|--------|---------|
| $\phi$ | phase field, 1 in the solid and 0 in the liquid |
| $c_1$ | overall solute concentration |
| $c_L$, $c_S$ | solute concentration of the liquid and solid phases |
| $f^L$, $f^S$ | free energies of the liquid and solid phases |
| $\epsilon_0$, $\epsilon_\phi$ | gradient energy coefficient, without and with anisotropy |
| $\epsilon_4$ | strength of the anisotropy |
| $W$ | height of the double-well barrier |
| $M_0$, $M_\phi$ | phase-field mobility, without and with anisotropy |
| $D^L$ | solute diffusivity in the liquid |
| $a_2$ | constant in the mobility, 47/90 |

## Phase concentrations

At every point, $c_L$ and $c_S$ follow from two conditions. The two phases have
equal chemical potential, and together they make up the overall concentration:

$$
\frac{\partial f^L}{\partial c_L} = \frac{\partial f^S}{\partial c_S}
$$

$$
c_1 = h(\phi) c_S + [1-h(\phi)] c_L
$$

## Phase evolution

$$
\frac{1}{M_{\phi}} \frac{\partial \phi}{\partial t}
= \nabla \cdot (\epsilon^2_{\phi}\nabla\phi)
+ W g^{\prime}(\phi)
+ h^\prime(\phi) \left[ f^L(c_L) - f^S(c_S) - (c_L - c_S) f^L_{c_L}(c_L) \right]
$$

The first term on the right is expanded as:

$$
\nabla \cdot (\epsilon^2_{\phi}\nabla\phi)
= \epsilon^2_{\phi} \nabla^2\phi + (\nabla \phi) \cdot (2\epsilon_{\phi}\nabla\epsilon_{\phi})
$$

The mobility is:

$$
M_{0} = \frac{W}{3 \epsilon_\phi^2 a_2 \zeta}
\qquad
\zeta = (c_L-c_S) D^L_{11} \frac{\partial^2 f^L}{\partial c_L^2} (c_L-c_S)
$$

## Anisotropy

The interface energy depends on direction through:

$$
a(\phi) = (1-3\epsilon_4)\left( 1+ \frac{4\epsilon_4}{1-3\epsilon_4}
\frac{ \phi_x^4 + \phi_y^4 + \phi_z^4}{ |\nabla\phi|^4 } \right)
$$

which gives the gradient energy coefficient and the mobility:

$$
\epsilon_\phi = \epsilon_0 a(\phi)
\qquad
M_{\phi} = M_{0} a(\phi)
$$

## Concentration evolution

$$
\frac{\partial c_1}{\partial t}
= \nabla \cdot \left( [1-h_d(\phi)] D_{11}^L \nabla c_L \right)
+ \nabla \cdot \left( \frac{\epsilon_{\phi}}{\sqrt{2W}} (c_L - c_S)
\frac{\partial \phi}{\partial t} \frac{\nabla \phi}{|\nabla \phi|} \right)
$$

The first term is diffusion. The second is the anti-trapping current. With
$D_\phi = [1-h_d(\phi)]D_{11}^L$, $K = 1/\sqrt{2W}$, $c_{LS} = c_L - c_S$ and
the interface normal $\hat{n}_\phi = \nabla\phi/|\nabla\phi|$, this becomes:

$$
\frac{\partial c_1}{\partial t}
= \nabla \cdot ( D_\phi \nabla c_L )
+ K \nabla \cdot ( \epsilon_{\phi} c_{LS} \dot{\phi} \hat{n}_{\phi} )
$$

**Term 1** expands to:

$$
\nabla \cdot ( D_\phi\nabla c_L )
= D_\phi\nabla^2 c_L + (\nabla D_\phi) \cdot (\nabla c_L)
$$

**Term 2** expands to terms 2.1 and 2.2:

$$
K \nabla \cdot \left( \epsilon_{\phi} c_{LS} \dot{\phi} \hat{n}_{\phi} \right)
= K \left[ \epsilon_{\phi} c_{LS} \dot{\phi} \nabla \cdot \hat{n}_{\phi}
+ \hat{n}_{\phi} \cdot \nabla (\epsilon_{\phi} c_{LS} \dot{\phi}) \right]
$$

and the gradient in term 2.2 is:

$$
\nabla (\epsilon_{\phi} c_{LS} \dot{\phi})
= c_{LS} \dot{\phi} \nabla \epsilon_{\phi}
+ \epsilon_{\phi} c_{LS} \nabla \dot{\phi}
+ \epsilon_{\phi} \dot{\phi} \nabla c_{LS}
$$
