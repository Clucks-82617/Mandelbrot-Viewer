# Mathematics

This is a small file containing my understanding of all of the mathematics related to any of the features I add
Mandelbrot Formula

  

$$

Z_{n+1} = Z_n^2 + c

$$

  
 Where C is the complex coordinate being checked and $Z_0$ = 0

 The actual shape and colours of the set are both determined by the value of Z after a certain number of iterations. 
- If the point diverges, then it will be coloured based on the rate of divergence
- If the point doesn't diverge, then it will be coloured black

  

## Checking Divergence
  

### The escape radius

  
To make the sequence diverge to infinity, we need a value where the increase from squaring is greater than the decrease from adding C

  

$$

\lvert Z_{n+1} \rvert = \lvert Z_n^2 +C \rvert \geq \lvert Z_n \rvert^2 - \lvert C \rvert

$$

  
  
The lower bound for $\lvert Z_{n+1} \rvert$ can be determined by comparing the increasing $\lvert Z_{n}\rvert^2$ with decreasing term $\lvert C \rvert$

  

If we take $\lvert C \rvert\leq2$,the max value of $\lvert C \rvert$ is 2, and so subtracting $\lvert C \rvert$ decreases by at most 2

Now, let $\lvert Z_n \rvert = 2 + \epsilon$  and substitute back into the reverse triangle inequality:

  
$$
\lvert Z_{n+1} \rvert \geq (2+\epsilon)^{2}-2 = 2+4\epsilon+\epsilon^2   
$$

$$
\lvert Z_{n}\rvert = 2+\epsilon
$$
$$
\lvert Z_{n+1} \rvert \geq 2+4\epsilon + \epsilon^{2} 
$$
  
Because $ \epsilon > 0  $, we know  $ 4\epsilon + \epsilon^{2} > \epsilon $, and so $ \lvert Z_{n} \rvert < \lvert Z_{n+1} \rvert $ 
Each iteration increases the distance past 2 from $ \epsilon $ to at least $ 4\epsilon+\epsilon^{2} > 4\epsilon $ 
The distance past 2 quadruples (at least) each iteration, so $ \lvert Z_{n} \rvert $ will diverge to infinity


- If $ \lvert C \rvert >2 $, on the first iteration, then $ \lvert Z_{1} \rvert = \lvert C \rvert > 2 $
- If we substitute that inequality into the reverse triangle inequality, where $ \lvert Z_{n} \rvert \geq \lvert C \rvert $:

$$ 
\lvert Z_{n+1} \rvert \geq \lvert Z_{n} \rvert ^{2} - \lvert C \rvert \geq \lvert Z_{n} \rvert ^{2} - \lvert Z_{n} \rvert 
$$


Factorising and shuffling around gives:

$$ 
\lvert Z_{{n+1}} \rvert \geq \lvert Z_{n} \rvert(\lvert C \rvert -1)
$$

This final, slightly dense inequality shows that as $ \lvert C \rvert>2 $, the factor $ (\lvert C \rvert -1) $ will be $ >1 $, and so $ \lvert Z_{n} \rvert $ will grow exponentially and diverge to infinity

From this, we can take the escape radius to be $ 2 $, and any point $ \lvert C \rvert >2 $ will diverge