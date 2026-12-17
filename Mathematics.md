# Mathematics

This is a small file containing my understanding of all of the mathematics related to any of the features I add
Mandelbrot Formula

  

$$

 z_{n+1} =  z_n^2 + c

$$

  
 Where $c$ is the complex coordinate being checked and $ z_0$ = 0

 The actual shape and colours of the set are both determined by the value of  z after a certain number of iterations. 
- If the point diverges, then it will be coloured based on the rate of divergence
- If the point doesn't diverge, then it will be coloured black

  

## Checking Divergence
  

### The escape radius

  
To make the sequence diverge to infinity, we need a value where the increase from squaring is greater than the decrease from adding c

  

$$

\lvert  z_{n+1} \rvert = \lvert  z_n^2 +c \rvert \geq \lvert  z_n \rvert^2 - \lvert c \rvert

$$

  
  
The lower bound for $\lvert  z_{n+1} \rvert$ can be determined by comparing the increasing $\lvert  z_{n}\rvert^2$ with decreasing term $\lvert c \rvert$

  

If we take $\lvert c \rvert\leq2$,the max value of $\lvert c \rvert$ is 2, and so subtracting $\lvert c \rvert$ decreases by at most 2

Now, let $\lvert  z_n \rvert = 2 + \epsilon$  and substitute back into the reverse triangle inequality:

  
$$
\lvert  z_{n+1} \rvert \geq (2+\epsilon)^{2}-2 = 2+4\epsilon+\epsilon^2   
$$

$$
\lvert  z_{n}\rvert = 2+\epsilon
$$
$$
\lvert  z_{n+1} \rvert \geq 2+4\epsilon + \epsilon^{2} 
$$
  
Because $ \epsilon > 0  $, we know  $ 4\epsilon + \epsilon^{2} > \epsilon $, and so $ \lvert  z_{n} \rvert < \lvert  z_{n+1} \rvert $ 
Each iteration increases the distance past 2 from $ \epsilon $ to at least $ 4\epsilon+\epsilon^{2} > 4\epsilon $ 
The distance past 2 quadruples (at least) each iteration, so $ \lvert  z_{n} \rvert $ will diverge to infinity


- If $ \lvert c \rvert >2 $, on the first iteration, then $ \lvert  z_{1} \rvert = \lvert c \rvert > 2 $
- If we substitute that inequality into the reverse triangle inequality, where $ \lvert  z_{n} \rvert \geq \lvert c \rvert $:

$$ 
\lvert  z_{n+1} \rvert \geq \lvert  z_{n} \rvert ^{2} - \lvert c \rvert \geq \lvert  z_{n} \rvert ^{2} - \lvert  z_{n} \rvert 
$$


Factorising and shuffling around gives:

$$ 
\lvert  z_{{n+1}} \rvert \geq \lvert  z_{n} \rvert(\lvert c \rvert -1)
$$

This final, slightly dense inequality shows that as $ \lvert c \rvert>2 $, the factor $ (\lvert c \rvert -1) $ will be $ >1 $, and so $ \lvert  z_{n} \rvert $ will grow exponentially and diverge to infinity

From this, we can take the escape radius to be $ 2 $, and any point $ \lvert c \rvert >2 $ will diverge