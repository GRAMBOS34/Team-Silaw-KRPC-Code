# Concepts that will appear

## Pose

A pose contains both the position coordinates and the rotation quaternion

### Quaternion

Long story short, this basically allows us to represent an object's orientation in 3D space as a complex number rather than discrete angles.

Represented as such:

$$
H = w + xi + yj + zk
$$

Where $i j \text{ and } k$ are imaginary parts

This borrows from the idea that we can represent a vector in 2D space as a complex number like:

$$
A = a + bi
$$

The caveat is that rotations in 2D don't depend on the order that they are rotated (they are commutative). Meaning that rotating by $\alpha$ then $\beta$ will produce the same output as rotating by $\beta$ then $\alpha$.

However, in 3D, the order of rotations do matter (they are **NOT** commutative). Merely using three (3) discrete angles to represent 3D orientation (See [Euler Angles](https://en.wikipedia.org/wiki/Euler_angles)) will produce an issue known as [Gimbal Lock](https://en.wikipedia.org/wiki/Gimbal_lock).

Quaternion multiplication is **NOT** commutative, therefore:

$$
q_A q_B \neq q_B q_A
$$

This basically means that tilting in the x-axis first then the y-axis will **NOT** produce the same final orientation as tilting in the y-axis first then the x-axis. We can retain this property due to the fact that:

$$
i^2 = j^2 = k^2 = ijk = -1
$$

And a consequence of this gives us the cyclical nature of quaternion multiplication:

$$
\begin{align}
ij &= k \\
jk &= i \\
ki &= j
\end{align}
$$

However, remember that quaternion multiplication is **NOT** commutative, this makes it so that:

$$
\begin{align}
ji &= -k \\
kj &= -i \\
ik &= -j
\end{align}
$$

These properties may look similar to vector multiplication (specifically the cross product) because we actually treat a 3D vector (with $xy \text{ and } z$ components) as a quaternion where the real part ($w$) is equal to zero.

Of course, I am glossing over a few things here, such as how $v \mapsto qvq^*$ and how we actually use half angles to get our desired rotation. So for more information, watch this video: https://www.youtube.com/watch?v=cSMVlTa-mfE

But in essence, this lets us manipulate the orientation using some multiplication while instead of complex trigonometric equations while avoiding gimbal lock.

Note that the trigonometric equations don't disappear. It's more accurate to say that they just don't happen every frame/loop iteration. It makes it somewhat easier to interpolate between orientations.

## Regex

This should only appear if you use the C++ node. The main reason being C++ can't parse JSON like python and turn it into a map (without using a 3rd party library anyway). So, in C++, we turn the file into one big string before we actually use regex to iterate over it and find matches.

The reason why we use regex instead of a json parser in C++ is because the docs doesn't say if we can or can't add any. So to be safe, we'll just stick with stuff in the standard library.

In essence, Regex is a sequence of characters that define a search pattern in text.

For more information, watch this: https://www.youtube.com/watch?v=V_DzcyGTXW0

## Markers

This is basically just the AR tracking marks that we need to aim the camera at.

For example:

This is how a checkpoint looks inside the program. Check under `krpc7th-simulator/share/logs` to find more. They are labeled `cheat_sheet.json` under some directories.

```json
{
	"checkpoint_id": 1,
	"position": [1.4421152111823452, -0.5013235815457989, 0.6649623093633403],
	"marker_pose": {
		"position": [1.451, -1.001, 0.6806],
		"quaternion": [-0.707106781187, 0.0, 0.0, 0.707106781187]
	},
	"score_bands": [
		{ "radius": 0.1, "level": 3 },
		{ "radius": 0.2, "level": 2 },
		{ "radius": 0.3, "level": 1 }
	],
	"attitude": {
		"quaternion": [
			0.705928907230986, -0.689998801417597, 0.12254331978784033,
			-0.10270913665940805
		],
		"centering_bands": [
			{ "angle": 10.0, "level": 3 },
			{ "angle": 20.0, "level": 2 },
			{ "angle": 30.0, "level": 1 }
		],
		"roll_bands": [
			{ "angle": 10.0, "level": 3 },
			{ "angle": 20.0, "level": 2 },
			{ "angle": 30.0, "level": 1 }
		]
	}
}
```

`marker_pose` represents the position and quaternion of the marker. Relative to where? As of now, I do not know.
