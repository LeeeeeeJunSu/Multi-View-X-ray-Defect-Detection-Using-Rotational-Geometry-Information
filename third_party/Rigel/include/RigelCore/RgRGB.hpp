///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgRGB.hpp

#ifndef __RG_RGBPIXEL__
#define __RG_RGBPIXEL__

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Gets a blue
///
/// @param	argb	The ARGB.
///
/// @return	The blue.

_DEV_HOST_DEVICE_ uchar GetBlue(uint argb) { return (uchar)((argb) & 0xff); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Gets a green
///
/// @param	argb	The ARGB.
///
/// @return	The green.

_DEV_HOST_DEVICE_ uchar GetGreen(uint argb) { return (uchar)((argb >> 8) & 0xff); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Gets a red
///
/// @param	argb	The ARGB.
///
/// @return	The red.

_DEV_HOST_DEVICE_ uchar GetRed(uint argb) { return (uchar)((argb >> 16) & 0xff); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Gets an alpha
///
/// @param	argb	The ARGB.
///
/// @return	The alpha.

_DEV_HOST_DEVICE_ uchar GetAlpha(uint argb) { return (uchar)((argb >> 24) & 0xff); }






namespace rg
{
	/// @ingroup CoreEnum
	/// @brief	Values that represent color tables
	enum ColorTable
	{
		AliceBlue = 0xFFF0F8FF,					///< AliceBlue = 0xFFF0F8FF,					
		AntiqueWhite = 0xFFFAEBD7,				///< AntiqueWhite = 0xFFFAEBD7,				
		Aqua = 0xFF00FFFF,						///< Aqua = 0xFF00FFFF,						
		Aquamarine = 0xFF7FFFD4,				///< Aquamarine = 0xFF7FFFD4,				
		Azure = 0xFFF0FFFF,						///< Azure = 0xFFF0FFFF,						
		Beige = 0xFFF5F5DC,						///< Beige = 0xFFF5F5DC,						
		Bisque = 0xFFFFE4C4,					///< Bisque = 0xFFFFE4C4,					
		Black = 0xFF000000,						///< Black = 0xFF000000,						
		BlanchedAlmond = 0xFFFFEBCD,			///< BlanchedAlmond = 0xFFFFEBCD,			
		Blue = 0xFF0000FF,						///< Blue = 0xFF0000FF,						
		BlueViolet = 0xFF8A2BE2,				///< BlueViolet = 0xFF8A2BE2,				
		Brown = 0xFFA52A2A,						///< Brown = 0xFFA52A2A,						
		BurlyWood = 0xFFDEB887,					///< BurlyWood = 0xFFDEB887,					
		CadetBlue = 0xFF5F9EA0,					///< CadetBlue = 0xFF5F9EA0,					
		Chartreuse = 0xFF7FFF00,				///< Chartreuse = 0xFF7FFF00,				
		Chocolate = 0xFFD2691E,					///< Chocolate = 0xFFD2691E,					
		Coral = 0xFFFF7F50,						///< Coral = 0xFFFF7F50,						
		CornflowerBlue = 0xFF6495ED,			///< CornflowerBlue = 0xFF6495ED,			
		Cornsilk = 0xFFFFF8DC,					///< Cornsilk = 0xFFFFF8DC,					
		Crimson = 0xFFDC143C,					///< Crimson = 0xFFDC143C,					
		Cyan = 0xFF00FFFF,						///< Cyan = 0xFF00FFFF,						
		DarkBlue = 0xFF00008B,					///< DarkBlue = 0xFF00008B,					
		DarkCyan = 0xFF008B8B,					///< DarkCyan = 0xFF008B8B,					
		DarkGoldenrod = 0xFFB8860B,				///< DarkGoldenrod = 0xFFB8860B,				
		DarkGray = 0xFFA9A9A9,					///< DarkGray = 0xFFA9A9A9,					
		DarkGreen = 0xFF006400,					///< DarkGreen = 0xFF006400,					
		DarkKhaki = 0xFFBDB76B,					///< DarkKhaki = 0xFFBDB76B,					
		DarkMagenta = 0xFF8B008B,				///< DarkMagenta = 0xFF8B008B,				
		DarkOliveGreen = 0xFF556B2F,			///< DarkOliveGreen = 0xFF556B2F,			
		DarkOrange = 0xFFFF8C00,				///< DarkOrange = 0xFFFF8C00,				
		DarkOrchid = 0xFF9932CC,				///< DarkOrchid = 0xFF9932CC,				
		DarkRed = 0xFF8B0000,					///< DarkRed = 0xFF8B0000,					
		DarkSalmon = 0xFFE9967A,				///< DarkSalmon = 0xFFE9967A,				
		DarkSeaGreen = 0xFF8FBC8B,				///< DarkSeaGreen = 0xFF8FBC8B,				
		DarkSlateBlue = 0xFF483D8B,				///< DarkSlateBlue = 0xFF483D8B,				
		DarkSlateGray = 0xFF2F4F4F,				///< DarkSlateGray = 0xFF2F4F4F,				
		DarkTurquoise = 0xFF00CED1,				///< DarkTurquoise = 0xFF00CED1,				
		DarkViolet = 0xFF9400D3,				///< DarkViolet = 0xFF9400D3,				
		DeepPink = 0xFFFF1493,					///< DeepPink = 0xFFFF1493,					
		DeepSkyBlue = 0xFF00BFFF,				///< DeepSkyBlue = 0xFF00BFFF,				
		DimGray = 0xFF696969,					///< DimGray = 0xFF696969,					
		DodgerBlue = 0xFF1E90FF,				///< DodgerBlue = 0xFF1E90FF,				
		Firebrick = 0xFFB22222,					///< Firebrick = 0xFFB22222,					
		FloralWhite = 0xFFFFFAF0,				///< FloralWhite = 0xFFFFFAF0,				
		ForestGreen = 0xFF228B22,				///< ForestGreen = 0xFF228B22,				
		Fuchsia = 0xFFFF00FF,					///< Fuchsia = 0xFFFF00FF,					
		Gainsboro = 0xFFDCDCDC,					///< Gainsboro = 0xFFDCDCDC,					
		GhostWhite = 0xFFF8F8FF,				///< GhostWhite = 0xFFF8F8FF,				
		Gold = 0xFFFFD700,						///< Gold = 0xFFFFD700,						
		Goldenrod = 0xFFDAA520,					///< Goldenrod = 0xFFDAA520,					
		Gray = 0xFF808080,						///< Gray = 0xFF808080,						
		Green = 0xFF00FF00,						///< Green = 0xFF00FF00,						
		GreenYellow = 0xFFADFF2F,				///< GreenYellow = 0xFFADFF2F,				
		Honeydew = 0xFFF0FFF0,					///< Honeydew = 0xFFF0FFF0,					
		HotPink = 0xFFFF69B4,					///< HotPink = 0xFFFF69B4,					
		IndianRed = 0xFFCD5C5C,					///< IndianRed = 0xFFCD5C5C,					
		Indigo = 0xFF4B0082,					///< Indigo = 0xFF4B0082,					
		Ivory = 0xFFFFFFF0,						///< Ivory = 0xFFFFFFF0,						
		Khaki = 0xFFF0E68C,						///< Khaki = 0xFFF0E68C,						
		Lavender = 0xFFE6E6FA,					///< Lavender = 0xFFE6E6FA,					
		LavenderBlush = 0xFFFFF0F5,				///< LavenderBlush = 0xFFFFF0F5,				
		LawnGreen = 0xFF7CFC00,					///< LawnGreen = 0xFF7CFC00,					
		LemonChiffon = 0xFFFFFACD,				///< LemonChiffon = 0xFFFFFACD,				
		LightBlue = 0xFFADD8E6,					///< LightBlue = 0xFFADD8E6,					
		LightCoral = 0xFFF08080,				///< LightCoral = 0xFFF08080,				
		LightCyan = 0xFFE0FFFF,					///< LightCyan = 0xFFE0FFFF,					
		LightGoldenrodYellow = 0xFFFAFAD2,		///< LightGoldenrodYellow = 0xFFFAFAD2,		
		LightGray = 0xFFD3D3D3,					///< LightGray = 0xFFD3D3D3,					
		LightGreen = 0xFF90EE90,				///< LightGreen = 0xFF90EE90,				
		LightPink = 0xFFFFB6C1,					///< LightPink = 0xFFFFB6C1,					
		LightSalmon = 0xFFFFA07A,				///< LightSalmon = 0xFFFFA07A,				
		LightSeaGreen = 0xFF20B2AA,				///< LightSeaGreen = 0xFF20B2AA,				
		LightSkyBlue = 0xFF87CEFA,				///< LightSkyBlue = 0xFF87CEFA,				
		LightSlateGray = 0xFF778899,			///< LightSlateGray = 0xFF778899,			
		LightSteelBlue = 0xFFB0C4DE,			///< LightSteelBlue = 0xFFB0C4DE,			
		LightYellow = 0xFFFFFFE0,				///< LightYellow = 0xFFFFFFE0,				
		Lime = 0xFF008000,						///< Lime = 0xFF008000,						
		LimeGreen = 0xFF32CD32,					///< LimeGreen = 0xFF32CD32,					
		Linen = 0xFFFAF0E6,						///< Linen = 0xFFFAF0E6,						
		Magenta = 0xFFFF00FF,					///< Magenta = 0xFFFF00FF,					
		Maroon = 0xFF800000,					///< Maroon = 0xFF800000,					
		MediumAquamarine = 0xFF66CDAA,			///< MediumAquamarine = 0xFF66CDAA,			
		MediumBlue = 0xFF0000CD,				///< MediumBlue = 0xFF0000CD,				
		MediumOrchid = 0xFFBA55D3,				///< MediumOrchid = 0xFFBA55D3,				
		MediumPurple = 0xFF9370DB,				///< MediumPurple = 0xFF9370DB,				
		MediumSeaGreen = 0xFF3CB371,			///< MediumSeaGreen = 0xFF3CB371,			
		MediumSlateBlue = 0xFF7B68EE,			///< MediumSlateBlue = 0xFF7B68EE,			
		MediumSpringGreen = 0xFF00FA9A,			///< MediumSpringGreen = 0xFF00FA9A,			
		MediumTurquoise = 0xFF48D1CC,			///< MediumTurquoise = 0xFF48D1CC,			
		MediumVioletRed = 0xFFC71585,			///< MediumVioletRed = 0xFFC71585,			
		MidnightBlue = 0xFF191970,				///< MidnightBlue = 0xFF191970,				
		MintCream = 0xFFF5FFFA,					///< MintCream = 0xFFF5FFFA,					
		MistyRose = 0xFFFFE4E1,					///< MistyRose = 0xFFFFE4E1,					
		Moccasin = 0xFFFFE4B5,					///< Moccasin = 0xFFFFE4B5,					
		NavajoWhite = 0xFFFFDEAD,				///< NavajoWhite = 0xFFFFDEAD,				
		Navy = 0xFF000080,						///< Navy = 0xFF000080,						
		OldLace = 0xFFFDF5E6,					///< OldLace = 0xFFFDF5E6,					
		Olive = 0xFF808000,						///< Olive = 0xFF808000,						
		OliveDrab = 0xFF6B8E23,					///< OliveDrab = 0xFF6B8E23,					
		Orange = 0xFFFFA500,					///< Orange = 0xFFFFA500,					
		OrangeRed = 0xFFFF4500,					///< OrangeRed = 0xFFFF4500,					
		Orchid = 0xFFDA70D6,					///< Orchid = 0xFFDA70D6,					
		PaleGoldenrod = 0xFFEEE8AA,				///< PaleGoldenrod = 0xFFEEE8AA,				
		PaleGreen = 0xFF98FB98,					///< PaleGreen = 0xFF98FB98,					
		PaleTurquoise = 0xFFAFEEEE,				///< PaleTurquoise = 0xFFAFEEEE,				
		PaleVioletRed = 0xFFDB7093,				///< PaleVioletRed = 0xFFDB7093,				
		PapayaWhip = 0xFFFFEFD5,				///< PapayaWhip = 0xFFFFEFD5,				
		PeachPuff = 0xFFFFDAB9,					///< PeachPuff = 0xFFFFDAB9,					
		Peru = 0xFFCD853F,						///< Peru = 0xFFCD853F,						
		Pink = 0xFFFFC0CB,						///< Pink = 0xFFFFC0CB,						
		Plum = 0xFFDDA0DD,						///< Plum = 0xFFDDA0DD,						
		PowderBlue = 0xFFB0E0E6,				///< PowderBlue = 0xFFB0E0E6,				
		Purple = 0xFF800080,					///< Purple = 0xFF800080,					
		Red = 0xFFFF0000,						///< Red = 0xFFFF0000,						
		RosyBrown = 0xFFBC8F8F,					///< RosyBrown = 0xFFBC8F8F,					
		RoyalBlue = 0xFF4169E1,					///< RoyalBlue = 0xFF4169E1,					
		SaddleBrown = 0xFF8B4513,				///< SaddleBrown = 0xFF8B4513,				
		Salmon = 0xFFFA8072,					///< Salmon = 0xFFFA8072,					
		SandyBrown = 0xFFF4A460,				///< SandyBrown = 0xFFF4A460,				
		SeaGreen = 0xFF2E8B57,					///< SeaGreen = 0xFF2E8B57,					
		SeaShell = 0xFFFFF5EE,					///< SeaShell = 0xFFFFF5EE,					
		Sienna = 0xFFA0522D,					///< Sienna = 0xFFA0522D,					
		Silver = 0xFFC0C0C0,					///< Silver = 0xFFC0C0C0,					
		SkyBlue = 0xFF87CEEB,					///< SkyBlue = 0xFF87CEEB,					
		SlateBlue = 0xFF6A5ACD,					///< SlateBlue = 0xFF6A5ACD,					
		SlateGray = 0xFF708090,					///< SlateGray = 0xFF708090,					
		Snow = 0xFFFFFAFA,						///< Snow = 0xFFFFFAFA,						
		SpringGreen = 0xFF00FF7F,				///< SpringGreen = 0xFF00FF7F,				
		SteelBlue = 0xFF4682B4,					///< SteelBlue = 0xFF4682B4,					
		Tan = 0xFFD2B48C,						///< Tan = 0xFFD2B48C,						
		Teal = 0xFF008080,						///< Teal = 0xFF008080,						
		Thistle = 0xFFD8BFD8,					///< Thistle = 0xFFD8BFD8,					
		Tomato = 0xFFFF6347,					///< Tomato = 0xFFFF6347,					
		Transparent = 0x00FFFFFF,				///< Transparent = 0x00FFFFFF,				
		Turquoise = 0xFF40E0D0,					///< Turquoise = 0xFF40E0D0,					
		Violet = 0xFFEE82EE,					///< Violet = 0xFFEE82EE,					
		Wheat = 0xFFF5DEB3,						///< Wheat = 0xFFF5DEB3,						
		White = 0xFFFFFFFF,						///< White = 0xFFFFFFFF,						
		WhiteSmoke = 0xFFF5F5F5,				///< WhiteSmoke = 0xFFF5F5F5,				
		Yellow = 0xFFFFFF00,					///< Yellow = 0xFFFFFF00,					
		YellowGreen = 0xFF9ACD32				///< YellowGreen = 0xFF9ACD32				
	};


	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A rgb.
	struct  rgb
	{
		uchar r;	///< An uchar to process
		uchar g;	///< An uchar to process
		uchar b;	///< An uchar to process

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ rgb() { r = g = b = 0; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ rgb(ColorTable val)
		{
			r = GetRed(val);
			g = GetGreen(val);
			b = GetBlue(val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	r_	The r.
		/// @param	g_	The g.
		/// @param	b_	The b.

		_DEV_HOST_DEVICE_ rgb(uchar r_, uchar g_, uchar b_) : r(r_), g(g_), b(b_) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ rgb(const uchar & val) { r = g = b = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	** Pass-through constructor for the Array base class.
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ rgb(const rgb & rhs) { r = rhs.r;	g = rhs.g;	b = rhs.b; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ rgb(const uchar rhs[3]) { r = rhs[0];	g = rhs[1];	b = rhs[2]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ rgb& operator=(const rgb& rhs) { r = rhs.r;	g = rhs.g;	b = rhs.b;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ rgb & operator=(const uchar rhs[3]) { r = rhs[0]; g = rhs[1];	b = rhs[2];	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	vec	The vector.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ rgb operator+(const rgb & vec) const { return rgb(r + vec.r, g + vec.g, b + vec.b); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	vec	The vector.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ rgb operator-(const rgb & vec) const { return rgb(r - vec.r, g - vec.g, b - vec.b); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	vec	The vector.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ const rgb & operator+=(const rgb & vec) { r += vec.r;	g += vec.g;	b += vec.b;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	vec	The vector.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ const rgb & operator-=(const rgb & vec) { r -= vec.r;	g -= vec.g;	b -= vec.b;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	f	An uchar to process.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ rgb operator *(const uchar & f) const { return rgb(r * f, g  * f, b  * f); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	f	A float to process.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ rgb operator *(const float & f) const { return rgb(uchar(r * f), uchar(g  * f), uchar(b  * f)); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	f	A RGB to process.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ rgb operator *(const rgb & f) const { return rgb(r * f.r, g  * f.g, b  * f.b); }

		_DEV_HOST_DEVICE_ bool operator<(const rgb & vec) const { return (r < vec.r && g < vec.g && b < vec.b); }   

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	vec	The vector.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_ bool operator==(const rgb & vec) const { return r == vec.r && g == vec.g && b == vec.b; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	vec	The vector.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_ bool operator!=(const rgb & vec) const { return r != vec.r || g != vec.g || b != vec.b; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets scalar value
		///
		/// @return	The scalar value.

		_DEV_HOST_DEVICE_ float getScalarValue() const { return sqrtf(float(r)* float(r) + float(g)* float(g) + float(b)* float(b)); }	/** Return the Euclidean norm of the vector defined by the RGB components. */

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets
		///
		/// @param	red  	The red.
		/// @param	green	The green.
		/// @param	blue 	The blue.

		_DEV_HOST_DEVICE_ void set(uchar red, uchar green, uchar blue) { r = red; g = green; b = blue; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the luminance
		///
		/// @return	The luminance.

		_DEV_HOST_DEVICE_ float getLuminance() const { return	(0.30f * float(r)) + (0.59f * float(g)) + (0.11f * float(b)); }
	};



	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A rgba.
	struct  rgba
	{
		uchar r;	///< An uchar to process
		uchar g;	///< An uchar to process
		uchar b;	///< An uchar to process
		uchar a;	///< if 0, completely transparent

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ rgba() { r = g = b = 0; a = 255; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.
		/// @param	a_ 	(Optional) A.

		_DEV_HOST_DEVICE_ rgba(ColorTable val, uchar a_ = 255 /*Opaque*/)
		{
			r = GetRed(val);
			g = GetGreen(val);
			b = GetBlue(val);
			a = a_;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	r_	The r.
		/// @param	g_	The g.
		/// @param	b_	The b.
		/// @param	a_	(Optional) A.

		_DEV_HOST_DEVICE_ rgba(uchar r_, uchar g_, uchar b_, uchar a_ = 255) : r(r_), g(g_), b(b_), a(a_) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ rgba(const uchar & val) { r = g = b = val; a = 255; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val  	The value.
		/// @param	alpha	(Optional) The alpha.

		_DEV_HOST_DEVICE_ rgba(const rgb& val, uchar alpha = 255) { r = val.r;  g = val.g; b = val.b; a = alpha; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	** Pass-through constructor for the Array base class.
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ rgba(const rgba & rhs) { r = rhs.r;	g = rhs.g;	b = rhs.b; a = rhs.a; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ rgba(const uchar rhs[4]) { r = rhs[0];	g = rhs[1];	b = rhs[2]; a = rhs[3]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ rgba& operator=(const rgba& rhs) { r = rhs.r;	g = rhs.g;	b = rhs.b;	a = rhs.a;  return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ rgba & operator=(const uchar rhs[4]) { r = rhs[0]; g = rhs[1];	b = rhs[2]; a = rhs[3];	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Uchar* casting operator
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ operator uchar*() { return &r; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the uchar*
		///
		/// @return	A const.

		_DEV_HOST_DEVICE_ operator const uchar*() const { return &r; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	vec	The vector.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ rgba operator+(const rgba & vec) const { return rgba(r + vec.r, g + vec.g, b + vec.b, a); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	vec	The vector.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ rgba operator-(const rgba & vec) const { return rgba(r - vec.r, g - vec.g, b - vec.b, a); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	vec	The vector.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ const rgba & operator+=(const rgba & vec) { r += vec.r;	g += vec.g;	b += vec.b;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	vec	The vector.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ const rgba & operator-=(const rgba & vec) { r -= vec.r;	g -= vec.g;	b -= vec.b;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	f	A RGBA to process.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ rgba operator *(const rgba& f) const { return rgba(r * f.r, g  * f.g, b  * f.b, a); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	f	A float to process.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ rgba operator *(const float & f) const { return rgba(uchar(r * f), uchar(g  * f), uchar(b  * f), a); }

		_DEV_HOST_DEVICE_ bool operator<(const rgba & vec) const { return (r < vec.r && g < vec.g && b < vec.b && a < vec.a); } 

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	vec	The vector.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_ bool operator==(const rgba & vec) const { return r == vec.r && g == vec.g && b == vec.b && a == vec.a; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	vec	The vector.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_ bool operator!=(const rgba & vec) const { return r != vec.r || g != vec.g || b != vec.b || a != vec.a; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets scalar value
		///
		/// @return	The scalar value.

		_DEV_HOST_DEVICE_ float getScalarValue() const { return sqrtf(float(r)* float(r) + float(g)* float(g) + float(b)* float(b)); }	/** Return the Euclidean norm of the vector defined by the rgba components. */

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets
		///
		/// @param	red  	The red.
		/// @param	green	The green.
		/// @param	blue 	The blue.
		/// @param	alpha	The alpha.

		_DEV_HOST_DEVICE_ void set(uchar red, uchar green, uchar blue, uchar alpha) { r = red; g = green; b = blue; a = alpha; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the luminance
		///
		/// @return	The luminance.

		_DEV_HOST_DEVICE_ float getLuminance() const { return	(0.30f * float(r)) + (0.59f * float(g)) + (0.11f * float(b)); }

	};

#ifndef __SUPPORT_GPU__
	RIGELCORE_API std::ostream & operator<<(std::ostream & os, const rg::rgb& c);   
	RIGELCORE_API std::ostream & operator<<(std::ostream & os, const rg::rgba& c);  

	RIGELCORE_API std::wostream & operator<<(std::wostream & os, const rg::rgb& c); 

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Stream insertion operator
	///
	/// @param        	os	The operating system.
	/// @param 		   	c 	A rg::rgba to process.
	///
	/// @return	The shifted result.

	RIGELCORE_API std::wostream & operator<<(std::wostream & os, const rg::rgba& c);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Stream extraction operator
	///
	/// @param        	os	The operating system.
	/// @param        	c 	A rg::rgb to process.
	///
	/// @return	The shifted result.

	RIGELCORE_API std::wistream & operator >> (std::wistream & os, rg::rgb& c);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Stream extraction operator
	///
	/// @param        	os	The operating system.
	/// @param        	c 	A rg::rgba to process.
	///
	/// @return	The shifted result.

	RIGELCORE_API std::wistream & operator >> (std::wistream & os, rg::rgba& c);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Convert this object into a string representation
	///
	/// @param	c	A rg::rgb to process.
	///
	/// @return	A rg::String that represents this object.

	RIGELCORE_API rg::String toString(const rg::rgb& c);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Convert this object into a string representation
	///
	/// @param	c	A rg::rgba to process.
	///
	/// @return	A rg::String that represents this object.

	RIGELCORE_API rg::String toString(const rg::rgba& c);

	template <typename Archive>

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Serialize this object to the given stream
	///
	/// @param        	archive	The archive.
	/// @param        	val	   	The value.

	inline void serialize(Archive& archive, rgb& val)
	{
		archive(rgMakeNvp2("r", val.r), rgMakeNvp2("g", val.g), rgMakeNvp2("b", val.b));
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Serialize this object to the given stream
	///
	/// @tparam	Archive	Type of the archive.
	/// @param        	archive	The archive.
	/// @param        	val	   	The value.

	template <typename Archive>
	inline void serialize(Archive& archive, rgba& val)
	{
		archive(rgMakeNvp2("r", val.r), rgMakeNvp2("g", val.g), rgMakeNvp2("b", val.b), rgMakeNvp2("a", val.a));
	}


//#include "RgVectorTypes.hpp"
//
//	rg::float4 normalize() const {return	rg::float4((float)r/255.0f, (float)g / 255.0f, (float)b / 255.0f, (float)a / 255.0f); }
//
//	void normalize(rg::float4& val) const {
//		val.x = (float)r / 255.0f;
//		val.y = (float)g / 255.0f;
//		val.z = (float)b / 255.0f;
//		val.w = (float)a / 255.0f;
//	}
//
//	void normalize(float* val) const {
//		val[0] = (float)r / 255.0f;
//		val[1] = (float)g / 255.0f;
//		val[2] = (float)b / 255.0f;
//		val[3] = (float)a / 255.0f;
//	}
#endif

}







#endif // __RG_RGBPIXEL__


