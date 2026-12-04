# Concepts that will appear

## Pose

A pose contains both the position coordinates and the rotation quaternion

### Quaternion

Long story short, this basically allows us to represent an object's orientation in 3D space as a sum rather than discrete angles.

Represented as such:

$$
\bold{H} = a + bi + cj + dk
$$

Where $i j \text{ and } k$ are imaginary parts

This borrows from the idea that we can represent a vector in 2D space as a complex number like:

$$
\bold{A} = a + bi
$$

The caveat is that rotations in 2D don't depend on the order that they are rotated (they are commutative). Meaning that rotating about the real axis before the $i$-axis will produce the same output as doing the opposite order.

However, in 3D, the order of rotations do matter (they are **NOT** commutative). Merely using three (3) discrete angles to represent 3D orientation (See [Euler Angles](https://en.wikipedia.org/wiki/Euler_angles)) will produce an issue known as [Gimbal Lock](https://en.wikipedia.org/wiki/Gimbal_lock).

For more information, watch this video: https://www.youtube.com/watch?v=cSMVlTa-mfE

But in essence, this lets us manipulate the orientation using some multiplication rather than going for complex trigonometric calculations.

## Regex

This should only appear if you use the C++ node. The main reason being C++ can't parse JSON like python and turn it into a map (without using a 3rd party library anyway). So, in C++, we turn the file into one big string before we actually use regex to iterate over it and find matches.

In essence, Regex is a sequence of characters that define a search pattern in text.

For more information, watch this: https://www.youtube.com/watch?v=V_DzcyGTXW0
