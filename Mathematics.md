# Mathematics

This is a small file containing my understanding of all of the mathematics related to any of the features I add

# Mandelbrot Formula

$$
Z_{n+1} = Z_n^2  + c
$$

- Where C is the complex coordinate being checked and $Z_0$ = 0
- The actual shape and colours of the set are both determined by the value of Z after a certain number of iterations
- If the point diverges, then it will be coloured based on the rate of divergance
- If the point doesn't diverge, then it will be coloured black 

### Checking Divergance

- We can check if a point diverges using the triangular inequality:

$$
\lvert a + b \rvert \leq \lvert a \rvert \lvert b \rvert 
$$

- It tells us the minimum distance between two 'quantities' based on their magnitudes
- Reversing it gives:

$$
\lvert a + b \rvert \geq \lvert \lvert a \rvert - \lvert b \rvert  \rvert
$$

- This shows that the length of the resultant vector can't exceed the sum of its individual lengths, and for a complex number:

$$
\lvert z_{n+1} \rvert \geq \lvert \lvert Z_n^2 \rvert - \lvert C \rvert  \rvert
$$




# Optimisations