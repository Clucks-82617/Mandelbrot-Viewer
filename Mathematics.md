# Mathematics


This is a small file containing my understanding of all of the mathematics related to any of the features I add

## Coordinate Systems

SFML and the complex plane have different ways of displaying coordinates

- SFML puts the origin in the top left, with x increasing to the right and y increasing downwards 
- On the complex plane, the real axis increases to the right and the imaginary axis increases upwards

So to turn a pixel into a complex number, first we move the origin to the middle of the screen (and we invert y too):

$$
x' = x-\frac{W}{2} \qquad y' = \frac{H}{2} - y
$$

Then we scale it, apply the zoom, and shift it to wherever we're looking:

$$
c_r = x'\frac{S}{Z}+m_r \qquad c_i = y'\frac{S}{Z}+m_i
$$

where:

- $(m_r, m_i)$ is the middle of the view, which starts at $(-0.5, 0)$
- $S$ is the scale factor, $\frac{3.5}{W}$
- $Z$ is the zoom level

Mandelbrot Formula

$$
z_{n+1} = z_n^2 + c
$$

Here $c$ is the point being checked and $z_0 = 0$. We keep applying this and see what happens:

- If it diverges to infinity, the pixel is coloured based on the rate of divergence
- If it doesn't diverge after 200 (or however many) iterations, it is coloured black and considered in the set

## The escape radius

Seeing as we can't iterate to infinity, we can use the  reverse triangle inequality to tell us the worst case, where adding $c$ pulls us back as much as possible:

$$
\lvert z_{n+1} \rvert \geq \lvert z_n \rvert^2 - \lvert c \rvert
$$

If $\lvert c \rvert \leq 2$: it might never diverge, but assume at some point it gets past 2, so $\lvert z_n \rvert = 2+\epsilon$. Then:

$$
\lvert z_{n+1} \rvert \geq (2+\epsilon)^2-2 = 2+4\epsilon+\epsilon^2
$$

The distance past 2 went from $\epsilon$ to more than $4\epsilon$. It at least quadruples every iteration, so this will diverge to infinity

If $\lvert c \rvert > 2$: we're past 2 straight away, since $z_1 = c$. From then on $\lvert z_n \rvert \geq \lvert c \rvert$, so:

$$
\lvert z_{n+1} \rvert \geq \lvert z_n \rvert^2 - \lvert z_n \rvert = \lvert z_n \rvert(\lvert z_n \rvert-1) \geq \lvert z_n \rvert(\lvert c \rvert-1)
$$

That bracket is bigger than 1, so it grows every iteration and diverges.

Either way, once $\lvert z_n \rvert > 2$ the sequence will diverge

## Optimisations

### Cardioid Detecting

When testing the viewer, I noticed that it was extremely slow around the large black areas. This is because these areas don't diverge, and so every pixel is being iterated through 200 (the default iteration number for my project) times to check for divergence. Luckily for me and my 12 year old laptop, there is a formula to check for the main cardioid.


First we need to understand that the points in the main cardioid don't just not diverge, but all settle towards their own fixed value, the 'attracting fixed point'


Let $z_{\ast}$ be the attracting fixed point, so:

$$
z_{\ast} = z_{\ast}^{2} +c
$$

To test whether coordinates near $z_{\ast}$ are attracted or repelled, assume we are off by a tiny 'nudge' (a complex perturbation) $\epsilon_{n} \in \mathbb{C}$, where $\lvert \epsilon_{n} \rvert$  is very small:


$$
z_{n}=z_{\ast} + \epsilon_{n}
$$


If we plug that into the Mandelbrot formula $z_{n+1}=z_{n}^{2}+c$:


$$
z_{\ast}+\epsilon_{n+1} = (z_{\ast}+\epsilon_{n})^{2}+c=z_{\ast}^{2}+2z_{\ast}\epsilon_{n}+\epsilon_{n}^{2}+c
$$

Simplifying:


$$
\epsilon_{n+1} = 2z_{\ast}\epsilon_{n}+\epsilon_{n}^2
$$

As $\lvert \epsilon_{n} \rvert$ is so small, we can drop it to give:


$$
\epsilon_{n+1} \approx 2z_{\ast}\epsilon_{n}
$$



If we take the modulus of both sides:


$$
\lvert \epsilon_{n+1} \rvert \approx \lvert 2z_{\ast} \rvert \lvert \epsilon_{n} \rvert
$$

- If $\lvert 2z_{\ast} \rvert < 1$, the offset shrinks every iteration, so $z_{\ast}$ is an attracting fixed point (inside the main cardioid)

- If $\lvert 2z_{\ast}\rvert > 1 $, the offset grows each iteration, so nearby points push away

- The boundary of the cardioid is $\lvert 2z_{\ast} \rvert=1$




Any complex number with modulus 1 can be written as $e^{i\theta}$ for $\theta \in [0,2\pi)$. Setting $2z_{\ast}=e^{i\theta}$ gives $z_{\ast} = \dfrac{1}{2}e^{i\theta}$. If we substitute this into $c=z_{\ast}-z_{\ast}^{2}$:



$$
c(\theta) = \frac{1}{2}e^{i\theta} - \frac{1}{4}e^{2i\theta}
$$



As $\theta$ goes from $0$ to $2\pi$, this traces the edge of the cardioid.

To test a point without picking an angle, we can subtract $\frac{1}{4}$(to make the shape simpler) factorise out $e^{i\theta}$ , 

$$
c-\frac{1}{4} = e^{i\theta}\left(\frac{1}{2} - \frac{1}{4}\left(e^{i\theta}+e^{-i\theta}\right)\right)
$$

and since $e^{i\theta}+e^{-i\theta} = 2\cos\theta$


$$
c-\frac{1}{4}=\frac{1}{2}(1-\cos \theta)e^{i\theta}
$$



So measured from $\left( \frac{1}{4}, 0 \right)$, a point on the edge of the cardioid is at angle $\theta$ and distance $\dfrac{1}{2}(1-\cos \theta)$, and a point that's inside has distance $r$:



$$
r\leq \frac{1}{2}(1-\cos \theta)
$$



Here $r^2=q$ and $\cos \theta= \frac{{x-\frac{1}{4}}}{r}$ , substituting and more shuffling:



$$
(2q+x-\frac{1}{4})^{2} \leq q
$$



I'll skip the rest of the tidying up and you can take my word that it gets to:




$$
q\left( q+x-\frac{1}{4} \right) \leq \frac{1}{4}y^2
$$



where

$$
q=\left( x-\frac{1}{4} \right)^{2} + y^{2}
$$

Any pixel that satisfies this condition is guaranteed to be inside the main cardioid, allowing the viewer to skip 200 iterations per pixel (inside the cardioid)