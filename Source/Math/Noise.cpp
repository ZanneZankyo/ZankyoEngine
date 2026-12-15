#include "Noise.h"

#include "Math.h"

//-----------------------------------------------------------------------------------------------
// Returns an uint32eger containing 32 reasonably-well-scrambled bits, based on a given
//	(signed) integer input parameter (position/index) and [optional] seed.  Kind of like looking
//	up a value in an infinitely large [non-existent] table of previously generated random numbers.
//
// The base bit-noise constants were designed to have distinctive and interesting bits,
//	and have so far produced seemingly excellent experimental test results.
//
uint32 Noise::Uint1D( int positionX, uint32 seed )
{
	constexpr uint32 BIT_NOISE1 = 0x68E31DA4; // 0b0110'1000'1110'0011'0001'1101'1010'0100;
	constexpr uint32 BIT_NOISE2 = 0xB5297A4D; // 0b1011'0101'0010'1001'0111'1010'0100'1101;
	constexpr uint32 BIT_NOISE3 = 0x1B56C4E9; // 0b0001'1011'0101'0110'1100'0100'1110'1001;

	uint32 mangledBits = (uint32) positionX;
	mangledBits *= BIT_NOISE1;
	mangledBits += seed;
	mangledBits ^= (mangledBits >> 8);
	mangledBits += BIT_NOISE2;
	mangledBits ^= (mangledBits << 8);
	mangledBits *= BIT_NOISE3;
	mangledBits ^= (mangledBits >> 8);
	return mangledBits;
}

uint32 Noise::Uint2D( int indexX, int indexY, uint32 seed )
{
	const int PRIME_NUMBER = 198491317; // Large prime number with non-boring bits
	return Uint1D( indexX + (PRIME_NUMBER * indexY), seed );
}

float Noise::ZeroToOne2D( int indexX, int indexY, uint32 seed )
{
	const double ONE_OVER_MAX_UINT = (1.0 / (double) 0xFFFFFFFF);
	return (float)( ONE_OVER_MAX_UINT * (double) Uint2D( indexX, indexY, seed ) );
}

//-----------------------------------------------------------------------------------------------
// Simplex noise functions (random-access / deterministic)
//
// Simplex noise (also by Ken Perlin) is supposedly faster than - and apparently superior to - 
//	Perlin noise, in that it is more organic-looking.  I'm not sure I like the look of it better,
//	though, and examples of cross-sectional 4D simplex noise look worse to me than 4D Perlin.
//
// Simplex noise is based on a regular simplex (2D triangle, 3D tetrahedron, 4-simplex/5-cell)
//	grid, which is a bit more fiddly, so I haven't written my own yet.
//
// #TODO: Implement simplex noise in 2D, 3D, 4D (1D simplex is identical to 1D Perlin, I think?)
// #TODO: Test actual simplex noise implementation in 2D/3D to compare speeds (branches vs. math!)


//-----------------------------------------------------------------------------------------------
uint32 Noise::Noise2DUint( int indexX, int indexY, uint32 seed )
{
	constexpr int PRIME_NUMBER = 198491317; // Large prime number with non-boring bits
	return Uint1D( indexX + (PRIME_NUMBER * indexY), seed );
}

//-----------------------------------------------------------------------------------------------
// Perlin noise is fractal noise with "gradient vector smoothing" applied.
//
// In 2D, gradients are unit-length vectors in various directions with even angular distribution.
//
float Noise::PerlinNoise2D(const Vector2f& position, float scale, uint32 numOctaves, float octavePersistence, float octaveScale, bool renormalize, uint32 seed)
{
	constexpr float OCTAVE_OFFSET = 0.636764989593174f; // Translation/bias to add to each octave
	constexpr Vector2f gradients[ 8 ] = // Normalized unit vectors in 8 quarter-cardinal directions
	{
		Vector2f( +0.923879533f, +0.382683432f ), //  22.5 degrees (ENE)
		Vector2f( +0.382683432f, +0.923879533f ), //  67.5 degrees (NNE)
		Vector2f( -0.382683432f, +0.923879533f ), // 112.5 degrees (NNW)
		Vector2f( -0.923879533f, +0.382683432f ), // 157.5 degrees (WNW)
		Vector2f( -0.923879533f, -0.382683432f ), // 202.5 degrees (WSW)
		Vector2f( -0.382683432f, -0.923879533f ), // 247.5 degrees (SSW)
		Vector2f( +0.382683432f, -0.923879533f ), // 292.5 degrees (SSE)
		Vector2f( +0.923879533f, -0.382683432f )	 // 337.5 degrees (ESE)
	};

	float totalNoise = 0.f;
	float totalAmplitude = 0.f;
	float currentAmplitude = 1.f;
	float invScale = (1.f / scale);
	Vector2f currentPos( position.x * invScale, position.y * invScale );

	for( uint32 octaveNum = 0; octaveNum < numOctaves; ++ octaveNum )
	{
		// Determine random unit "gradient vectors" for surrounding corners
		Vector2f cellMins( floorf( currentPos.x ), floorf( currentPos.y ) );
		Vector2f cellMaxs( cellMins.x + 1.f, cellMins.y + 1.f );
		int indexWestX  = (int) cellMins.x;
		int indexSouthY = (int) cellMins.y;
		int indexEastX  = indexWestX  + 1;
		int indexNorthY = indexSouthY + 1;

		uint32 noiseSW = Noise::Noise2DUint( indexWestX, indexSouthY, seed );
		uint32 noiseSE = Noise::Noise2DUint( indexEastX, indexSouthY, seed );
		uint32 noiseNW = Noise::Noise2DUint( indexWestX, indexNorthY, seed );
		uint32 noiseNE = Noise::Noise2DUint( indexEastX, indexNorthY, seed );

		const Vector2f& gradientSW = gradients[ noiseSW & 0x00000007 ];
		const Vector2f& gradientSE = gradients[ noiseSE & 0x00000007 ];
		const Vector2f& gradientNW = gradients[ noiseNW & 0x00000007 ];
		const Vector2f& gradientNE = gradients[ noiseNE & 0x00000007 ];

		// Dot each corner's gradient with displacement from corner to position
		Vector2f displacementFromSW( currentPos.x - cellMins.x, currentPos.y - cellMins.y );
		Vector2f displacementFromSE( currentPos.x - cellMaxs.x, currentPos.y - cellMins.y );
		Vector2f displacementFromNW( currentPos.x - cellMins.x, currentPos.y - cellMaxs.y );
		Vector2f displacementFromNE( currentPos.x - cellMaxs.x, currentPos.y - cellMaxs.y );

		float dotSouthWest = Vector2f::Dot( gradientSW, displacementFromSW );
		float dotSouthEast = Vector2f::Dot( gradientSE, displacementFromSE );
		float dotNorthWest = Vector2f::Dot( gradientNW, displacementFromNW );
		float dotNorthEast = Vector2f::Dot( gradientNE, displacementFromNE );

		// Do a smoothed (nonlinear) weighted average of dot results
		float weightEast = Math::SmoothStep3( displacementFromSW.x );
		float weightNorth = Math::SmoothStep3( displacementFromSW.y );
		float weightWest = 1.f - weightEast;
		float weightSouth = 1.f - weightNorth;

		float blendSouth = (weightEast * dotSouthEast) + (weightWest * dotSouthWest);
		float blendNorth = (weightEast * dotNorthEast) + (weightWest * dotNorthWest);
		float blendTotal = (weightSouth * blendSouth) + (weightNorth * blendNorth);
		float noiseThisOctave = 1.5f * blendTotal; // 2D Perlin is in ~[-.66,.66]; map to ~[-1,1]
		
		// Accumulate results and prepare for next octave (if any)
		totalNoise += noiseThisOctave * currentAmplitude;
		totalAmplitude += currentAmplitude;
		currentAmplitude *= octavePersistence;
		currentPos *= octaveScale;
		currentPos.x += OCTAVE_OFFSET; // Add "irrational" offset to de-align octave grids
		currentPos.y += OCTAVE_OFFSET; // Add "irrational" offset to de-align octave grids
		++ seed; // Eliminates octaves "echoing" each other (since each octave is uniquely seeded)
	}

	// Re-normalize total noise to within [-1,1] and fix octaves pulling us far away from limits
	if( renormalize && totalAmplitude > 0.f )
	{
		totalNoise /= totalAmplitude;				// Amplitude exceeds 1.0 if octaves are used
		totalNoise = (totalNoise * 0.5f) + 0.5f;	// Map to [0,1]
		totalNoise = Math::SmoothStep3( totalNoise );		// Push towards extents (octaves pull us away)
		totalNoise = (totalNoise * 2.0f) - 1.f;		// Map back to [-1,1]
	}

	return totalNoise;
}

float Noise::FractalNoise2D(const Vector2f& position, float scale, uint32 numOctaves, float octavePersistence, float octaveScale, bool renormalize, uint32 seed)
{
	const float OCTAVE_OFFSET = 0.636764989593174f; // Translation/bias to add to each octave

	float totalNoise = 0.f;
	float totalAmplitude = 0.f;
	float currentAmplitude = 1.f;
	float invScale = (1.f / scale);
	Vector2 currentPos( position.x * invScale, position.y * invScale );

	for( uint32 octaveNum = 0; octaveNum < numOctaves; ++ octaveNum )
	{
		// Determine noise values at nearby integer "grid point" positions
		Vector2 cellMins( floorf( currentPos.x ), floorf( currentPos.y ) );
		int indexWestX = (int) cellMins.x;
		int indexSouthY = (int) cellMins.y;
		int indexEastX = indexWestX + 1;
		int indexNorthY = indexSouthY + 1;
		float valueSouthWest = ZeroToOne2D( indexWestX, indexSouthY, seed );
		float valueSouthEast = ZeroToOne2D( indexEastX, indexSouthY, seed );
		float valueNorthWest = ZeroToOne2D( indexWestX, indexNorthY, seed );
		float valueNorthEast = ZeroToOne2D( indexEastX, indexNorthY, seed );

		// Do a smoothed (nonlinear) weighted average of nearby grid point values
		Vector2 displacementFromMins = currentPos - cellMins;
		float weightEast  = Math::SmoothStep3( displacementFromMins.x );
		float weightNorth = Math::SmoothStep3( displacementFromMins.y );
		float weightWest  = 1.f - weightEast;
		float weightSouth = 1.f - weightNorth;

		float blendSouth = (weightEast * valueSouthEast) + (weightWest * valueSouthWest);
		float blendNorth = (weightEast * valueNorthEast) + (weightWest * valueNorthWest);
		float blendTotal = (weightSouth * blendSouth) + (weightNorth * blendNorth);
		float noiseThisOctave = 2.f * (blendTotal - 0.5f); // Map from [0,1] to [-1,1]

		// Accumulate results and prepare for next octave (if any)
		totalNoise += noiseThisOctave * currentAmplitude;
		totalAmplitude += currentAmplitude;
		currentAmplitude *= octavePersistence;
		currentPos *= octaveScale;
		currentPos.x += OCTAVE_OFFSET; // Add "irrational" offsets to noise position components
		currentPos.y += OCTAVE_OFFSET; //	at each octave to break up their grid alignment
		++ seed; // Eliminates octaves "echoing" each other (since each octave is uniquely seeded)
	}

	// Re-normalize total noise to within [-1,1] and fix octaves pulling us far away from limits
	if( renormalize && totalAmplitude > 0.f )
	{
		totalNoise /= totalAmplitude;				// Amplitude exceeds 1.0 if octaves are used
		totalNoise = (totalNoise * 0.5f) + 0.5f;	// Map to [0,1]
		totalNoise = Math::SmoothStep3( totalNoise );		// Push towards extents (octaves pull us away)
		totalNoise = (totalNoise * 2.0f) - 1.f;		// Map back to [-1,1]
	}

	return totalNoise;
}