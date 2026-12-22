#pragma once
#include <cmath>

namespace sgl
{
	// ========================================================
	// Vec2
	// ========================================================
	struct Vec2
	{
		float x;
		float y;

		float length()
		{
			return static_cast<float>(std::sqrt(std::pow(x, 2) + std::pow(y, 2)));
		}

		Vec2 normalize()
		{
			float invLen = 1.f / length();
			return Vec2{ x * invLen, y * invLen };
		}
	};

	constexpr bool operator==(Vec2 first, Vec2 second)
	{
		return (first.x == second.x && first.y == second.y);
	}
	static_assert(Vec2{ 1.f, 2.f } == Vec2{ 1.f, 2.f });
	static_assert(Vec2{ 1.f, 2.f } != Vec2{ 1.f, 3.f });

	constexpr Vec2 operator+(Vec2 first, Vec2 second)
	{
		return Vec2{ first.x + second.x, first.y + second.y };
	}
	static_assert(Vec2{ 1.f, 2.f } + Vec2{ 3.f, 5.f } == Vec2{ 4.f, 7.f });

	constexpr Vec2 operator-(Vec2 first, Vec2 second)
	{
		return Vec2{ first.x - second.x, first.y - second.y };
	}
	static_assert(Vec2{ 3.f, 5.f } - Vec2{ 1.f, 2.f } == Vec2{ 2.f, 3.f });

	constexpr Vec2 operator*(float first, Vec2 second) {
		return Vec2{ first * second.x, first * second.y };
	}
	constexpr Vec2 operator*(Vec2 first, float second)
	{
		return operator*(second, first);
	}
	static_assert(2.5f * Vec2{ 4.f, 6.f } == Vec2{ 10.f, 15.f });
	static_assert(Vec2{ 4.f, 6.f } * 2.5f == Vec2{ 10.f, 15.f });

	constexpr Vec2 operator/(Vec2 first, float second)
	{
		return Vec2{ first.x / second, first.y / second };
	}
	static_assert(Vec2{ 4.f, 6.f } / 2.f == Vec2{ 2.f, 3.f });

	constexpr float dot(Vec2 first, Vec2 second)
	{
		return first.x * second.x + first.y * second.y;
	}
	static_assert(sgl::dot(Vec2{ 1.f, 2.f }, Vec2{ 3.f, 2.f }) == 7.f);

	constexpr float cross(Vec2 first, Vec2 second)
	{
		return first.x * second.y - first.y * second.x;
	}
	static_assert(sgl::cross(Vec2{ 1.f, 2.f }, Vec2{ 3.f, 2.f }) == -4.f);


	// ========================================================
	// Vec3
	// ========================================================
	struct Vec3
	{
		float x;
		float y;
		float z;

		float length()
		{
			return static_cast<float>(std::sqrt(std::pow(x, 2) + std::pow(y, 2) + std::pow(z, 2)));
		}

		Vec3 normalize()
		{
			float invLen = 1.f / length();
			return Vec3{ x * invLen, y * invLen, z * invLen };
		}
	};

	constexpr bool operator==(Vec3 first, Vec3 second)
	{
		return (first.x == second.x && first.y == second.y && first.z == second.z);
	}
	static_assert(Vec3{ 1.f, 2.f, 3.f } == Vec3{ 1.f, 2.f, 3.f });
	static_assert(Vec3{ 1.f, 2.f, 3.f } != Vec3{ 1.f, 2.f, 2.f });

	constexpr Vec3 operator+(Vec3 first, Vec3 second)
	{
		return Vec3{ first.x + second.x, first.y + second.y, first.z + second.z };
	}
	static_assert(Vec3{ 1.f, 2.f, 3.f } + Vec3{ 3.f, 5.f, 0.f } == Vec3{ 4.f, 7.f, 3.f });

	constexpr Vec3 operator-(Vec3 first, Vec3 second)
	{
		return Vec3{ first.x - second.x, first.y - second.y, first.z - second.z };
	}
	static_assert(Vec3{ 3.f, 5.f, 0.f } - Vec3{ 1.f, 2.f, 3.f } == Vec3{ 2.f, 3.f, -3.f });

	constexpr Vec3 operator*(float first, Vec3 second)
	{
		return Vec3{ first * second.x, first * second.y, first * second.z };
	}
	constexpr Vec3 operator*(Vec3 first, float second)
	{
		return operator*(second, first);
	}
	static_assert(2.5f * Vec3{ 4.f, 6.f, 2.f } == Vec3{ 10.f, 15.f, 5.f });
	static_assert(Vec3{ 4.f, 6.f, 2.f } * 2.5f == Vec3{ 10.f, 15.f, 5.f });

	constexpr Vec3 operator/(Vec3 first, float second)
	{
		return Vec3{ first.x / second, first.y / second, first.z / second };
	}
	static_assert(Vec3{ 4.f, 6.f, 12.f } / 2.f == Vec3{ 2.f, 3.f, 6.f });

	constexpr float dot(Vec3 first, Vec3 second)
	{
		return first.x * second.x + first.y * second.y + first.z * second.z;
	}
	static_assert(sgl::dot(Vec3{ 1.f, 2.f, 3.f }, Vec3{ 3.f, 2.f, 1.f }) == 10.f);

	constexpr Vec3 cross(Vec3 first, Vec3 second)
	{
		return Vec3{ first.y * second.z - first.z * second.y,
			-first.x * second.z + first.z * second.x,
			first.x * second.y - first.y * second.x };
	}
	static_assert(sgl::cross(Vec3{ 4.f, 9.f, 2.f }, Vec3{ 8.f, 2.f, -2.f }) == Vec3{ -22.f, 24.f, -64.f });


	// ========================================================
	// Vec4
	// ========================================================
	struct Vec4
	{
		float x;
		float y;
		float z;
		float w;

		float length()
		{
			return static_cast<float>(std::sqrt(std::pow(x, 2) + std::pow(y, 2) + std::pow(z, 2) + std::pow(w, 2)));
		}

		Vec4 normalize()
		{
			float invLen = 1.f / length();
			return Vec4{ x * invLen, y * invLen, z * invLen, w * invLen };
		}
	};

	constexpr bool operator==(Vec4 first, Vec4 second)
	{
		return (first.x == second.x && first.y == second.y && first.z == second.z && first.w == second.w);
	}
	static_assert(Vec4{ 1.f, 2.f, 3.f, 4.f } == Vec4{ 1.f, 2.f, 3.f, 4.f });
	static_assert(Vec4{ 1.f, 2.f, 3.f, 4.f } != Vec4{ 1.f, 2.f, 2.f, 4.f });

	constexpr Vec4 operator+(Vec4 first, Vec4 second)
	{
		return Vec4{ first.x + second.x, first.y + second.y, first.z + second.z, first.w + second.w };
	}
	static_assert(Vec4{ 1.f, 2.f, 3.f, 4.f } + Vec4{ 3.f, 5.f, 0.f, -4.f } == Vec4{ 4.f, 7.f, 3.f, 0.f });

	constexpr Vec4 operator-(Vec4 first, Vec4 second)
	{
		return Vec4{ first.x - second.x, first.y - second.y, first.z - second.z, first.w - second.w };
	}
	static_assert(Vec4{ 3.f, 5.f, 0.f, 4.f } - Vec4{ 1.f, 2.f, 3.f, -4.f } == Vec4{ 2.f, 3.f, -3.f, 8.f });

	constexpr Vec4 operator*(float first, Vec4 second)
	{
		return Vec4{ first * second.x, first * second.y, first * second.z, first * second.w };
	}
	constexpr Vec4 operator*(Vec4 first, float second)
	{
		return operator*(second, first);
	}
	static_assert(2.5f * Vec4{ 4.f, 6.f, 2.f, -8.f } == Vec4{ 10.f, 15.f, 5.f, -20.f });
	static_assert(Vec4{ 4.f, 6.f, 2.f, -8.f } * 2.5f == Vec4{ 10.f, 15.f, 5.f, -20.f });

	constexpr Vec4 operator/(Vec4 first, float second)
	{
		return Vec4{ first.x / second, first.y / second, first.z / second, first.w / second };
	}
	static_assert(Vec4{ 4.f, 6.f, 12.f, 0.f } / 2.f == Vec4{ 2.f, 3.f, 6.f, 0.f });

	constexpr float dot(Vec4 first, Vec4 second)
	{
		return first.x * second.x + first.y * second.y + first.z * second.z + first.w * second.w;
	}
	static_assert(sgl::dot(Vec4{ 1.f, 2.f, 3.f, 4.f }, Vec4{ 4.f, 3.f, 2.f, 1.f }) == 20.f);


	// ========================================================
	// Mat3
	// ========================================================
	struct Mat3
	{
		Vec3 col1;
		Vec3 col2;
		Vec3 col3;
	};

	constexpr bool operator==(Mat3 first, Mat3 second)
	{
		return (first.col1 == second.col1 && first.col2 == second.col2 && first.col3 == second.col3);
	}
	static_assert(Mat3{ Vec3{ 1.f, 2.f, 3.f }, Vec3{ 4.f, 5.f, 6.f }, Vec3{ 7.f, 8.f, 9.f } } ==
		Mat3{ Vec3{ 1.f, 2.f, 3.f }, Vec3{ 4.f, 5.f, 6.f }, Vec3{ 7.f, 8.f, 9.f } });
	static_assert(Mat3{ Vec3{ 1.f, 2.f, 3.f }, Vec3{ 4.f, 6.f, 6.f }, Vec3{ 7.f, 8.f, 9.f } } !=
		Mat3{ Vec3{ 1.f, 2.f, 3.f }, Vec3{ 4.f, 5.f, 6.f }, Vec3{ 7.f, 8.f, 9.f } });

	constexpr Mat3 operator+(Mat3 first, Mat3 second)
	{
		return Mat3{ first.col1 + second.col1, first.col2 + second.col2, first.col3 + second.col3 };
	}
	static_assert(Mat3{ Vec3{ 1.f, 2.f, 3.f }, Vec3{ 4.f, 5.f, 6.f }, Vec3{ 7.f, 8.f, 9.f } } +
		Mat3{ Vec3{ 0.f, 4.f, -5.f }, Vec3{ -4.f, 5.f, 100.f }, Vec3{ -10.f, 0.5f, -1.5f } } ==
		Mat3{ Vec3{ 1.f, 6.f, -2.f }, Vec3{ 0.f, 10.f, 106.f }, Vec3{ -3.f, 8.5f, 7.5f } });

	constexpr Mat3 operator-(Mat3 first, Mat3 second)
	{
		return Mat3{ first.col1 - second.col1, first.col2 - second.col2, first.col3 - second.col3 };
	}
	static_assert(Mat3{ Vec3{ 1.f, 6.f, -2.f }, Vec3{ 0.f, 10.f, 106.f }, Vec3{ -3.f, 8.5f, 7.5f } } -
		Mat3{ Vec3{ 0.f, 4.f, -5.f }, Vec3{ -4.f, 5.f, 100.f }, Vec3{ -10.f, 0.5f, -1.5f } } ==
		Mat3{ Vec3{ 1.f, 2.f, 3.f }, Vec3{ 4.f, 5.f, 6.f }, Vec3{ 7.f, 8.f, 9.f } });

	constexpr Mat3 operator*(Mat3 first, Mat3 second)
	{
		return Mat3{
			Vec3{
				first.col1.x * second.col1.x + first.col2.x * second.col1.y + first.col3.x * second.col1.z,
				first.col1.y * second.col1.x + first.col2.y * second.col1.y + first.col3.y * second.col1.z,
				first.col1.z * second.col1.x + first.col2.z * second.col1.y + first.col3.z * second.col1.z
			},
			Vec3{
				first.col1.x * second.col2.x + first.col2.x * second.col2.y + first.col3.x * second.col2.z,
				first.col1.y * second.col2.x + first.col2.y * second.col2.y + first.col3.y * second.col2.z,
				first.col1.z * second.col2.x + first.col2.z * second.col2.y + first.col3.z * second.col2.z
			},
			Vec3{
				first.col1.x * second.col3.x + first.col2.x * second.col3.y + first.col3.x * second.col3.z,
				first.col1.y * second.col3.x + first.col2.y * second.col3.y + first.col3.y * second.col3.z,
				first.col1.z * second.col3.x + first.col2.z * second.col3.y + first.col3.z * second.col3.z
			}
		};
	}
	static_assert(
		Mat3{ Vec3{ 1.f, 2.f, 3.f }, Vec3{ 4.f, 5.f, 6.f }, Vec3{ 7.f, 8.f, 9.f } } *
		Mat3{ Vec3{ 1.f, 2.f, 3.f }, Vec3{ 4.f, 5.f, 6.f }, Vec3{ 7.f, 8.f, 9.f } } ==
		Mat3{ Vec3{ 30.f, 36.f, 42.f }, Vec3{ 66.f, 81.f, 96.f }, Vec3{ 102.f, 126.f, 150.f } }
		);

	constexpr Vec3 operator*(Mat3 first, Vec3 second)
	{
		return Vec3{ first.col1.x * second.x + first.col2.x * second.y + first.col3.x * second.z,
			   first.col1.y * second.x + first.col2.y * second.y + first.col3.y * second.z,
			   first.col1.z * second.x + first.col2.z * second.y + first.col3.z * second.z };
	}
	static_assert(Mat3{ Vec3{ 1.f, 2.f, 3.f }, Vec3{ 4.f, 5.f, 6.f }, Vec3{ 7.f, 8.f, 9.f } } *
		Vec3{ 1.f, 2.f, 3.f } == Vec3{ 30.f, 36.f, 42.f });

	constexpr Mat3 operator*(float first, Mat3 second)
	{
		return Mat3{ first * second.col1, first * second.col2, first * second.col3 };
	}
	constexpr Mat3 operator*(Mat3 first, float second)
	{
		return operator*(second, first);
	}
	static_assert(-2.f *
		Mat3{
			Vec3{ 1.f, 2.f, 3.f }, Vec3{ 4.f, 5.f, 6.f }, Vec3{ 7.f, 8.f, 9.f }
		} ==
		Mat3{
			Vec3{ -2.f, -4.f, -6.f }, Vec3{ -8.f, -10.f, -12.f }, Vec3{ -14.f, -16.f, -18.f }
		});
	static_assert(
		Mat3{
			Vec3{ 1.f, 2.f, 3.f }, Vec3{ 4.f, 5.f, 6.f }, Vec3{ 7.f, 8.f, 9.f }
		} * -2.f ==
		Mat3{
			Vec3{ -2.f, -4.f, -6.f }, Vec3{ -8.f, -10.f, -12.f }, Vec3{ -14.f, -16.f, -18.f }
		});

	constexpr Mat3 operator/(Mat3 first, float second)
	{
		return Mat3{ first.col1 / second, first.col2 / second, first.col3 / second };
	}
	static_assert(
		Mat3{
			Vec3{ 1.f, 2.f, 3.f }, Vec3{ 4.f, 5.f, 6.f }, Vec3{ 7.f, 8.f, 9.f }
		} / -0.5f ==
		Mat3{
			Vec3{ -2.f, -4.f, -6.f }, Vec3{ -8.f, -10.f, -12.f }, Vec3{ -14.f, -16.f, -18.f }
		});


	// ========================================================
	// Mat4
	// ========================================================
	struct Mat4
	{
		Vec4 col1;
		Vec4 col2;
		Vec4 col3;
		Vec4 col4;

		Mat4 transpose()
		{
			return Mat4{
				Vec4{ col1.x, col2.x, col3.x, col4.x },
				Vec4{ col1.y, col2.y, col3.y, col4.y },
				Vec4{ col1.z, col2.z, col3.z, col4.z },
				Vec4{ col1.w, col2.w, col3.w, col4.w }
			};
		}

		static Mat4 Model()
		{
			return Mat4{
				Vec4{ 1.f, 0.f, 0.f, 0.f },
				Vec4{ 0.f, 1.f, 0.f, 0.f },
				Vec4{ 0.f, 0.f, 1.f, 0.f },
				Vec4{ 0.f, 0.f, 0.f, 1.f }
			};
		}
	};

	constexpr bool operator==(Mat4 first, Mat4 second)
	{
		return (
			first.col1 == second.col1 &&
			first.col2 == second.col2 &&
			first.col3 == second.col3 &&
			first.col4 == second.col4);
	}
	static_assert(
		Mat4{
			Vec4{ 1.f, 2.f, 3.f, 4.f },
			Vec4{ 5.f, 6.f, 7.f, 8.f },
			Vec4{ 9.f, 10.f, 11.f, 12.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f }
		} ==
		Mat4{
			Vec4{ 1.f, 2.f, 3.f, 4.f },
			Vec4{ 5.f, 6.f, 7.f, 8.f },
			Vec4{ 9.f, 10.f, 11.f, 12.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f }
		});
	static_assert(
		Mat4{
			Vec4{ 1.f, 2.f, 3.f, 4.f },
			Vec4{ 5.f, 6.f, 7.f, 8.f },
			Vec4{ 9.f, 10.f, 11.f, 12.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f }
		} !=
		Mat4{
			Vec4{ 1.f, 2.f, 3.f, 4.f },
			Vec4{ 5.f, -6.f, 7.f, 8.f },
			Vec4{ 9.f, 10.f, 11.f, 12.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f } });

	constexpr Mat4 operator+(Mat4 first, Mat4 second)
	{
		return Mat4{
			first.col1 + second.col1,
			first.col2 + second.col2,
			first.col3 + second.col3,
			first.col4 + second.col4 };
	}
	static_assert(
		Mat4{
			Vec4{ 1.f, 2.f, 3.f, 4.f },
			Vec4{ 5.f, 6.f, 7.f, 8.f },
			Vec4{ 9.f, 10.f, 11.f, 12.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f }
		} +
		Mat4{
			Vec4{ 0.f, 4.f, -5.f, 1.f },
			Vec4{ -4.f, 5.f, 100.f, 1.f },
			Vec4{ -10.f, 0.5f, -1.5f, 1.f },
			Vec4{ 0.f, -0.f, 0.f, 0.f }
		} ==
		Mat4{
			Vec4{ 1.f, 6.f, -2.f, 5.f },
			Vec4{ 1.f, 11.f, 107.f, 9.f },
			Vec4{ -1.f, 10.5f, 9.5f, 13.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f }
		});

	constexpr Mat4 operator-(Mat4 first, Mat4 second)
	{
		return Mat4{
			first.col1 - second.col1,
			first.col2 - second.col2,
			first.col3 - second.col3,
			first.col4 - second.col4 };
	}
	static_assert(
		Mat4{
			Vec4{ 1.f, 6.f, -2.f, 5.f },
			Vec4{ 1.f, 11.f, 107.f, 9.f },
			Vec4{ -1.f, 10.5f, 9.5f, 13.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f }
		} -
		Mat4{
			Vec4{ 0.f, 4.f, -5.f, 1.f },
			Vec4{ -4.f, 5.f, 100.f, 1.f },
			Vec4{ -10.f, 0.5f, -1.5f, 1.f },
			Vec4{ 0.f, -0.f, 0.f, 0.f }
		} ==
		Mat4{
			Vec4{ 1.f, 2.f, 3.f, 4.f },
			Vec4{ 5.f, 6.f, 7.f, 8.f },
			Vec4{ 9.f, 10.f, 11.f, 12.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f }
		});

	constexpr Mat4 operator*(Mat4 first, Mat4 second)
	{
		return Mat4{
			Vec4{
				first.col1.x * second.col1.x + first.col2.x * second.col1.y + first.col3.x * second.col1.z + first.col4.x * second.col1.w,
				first.col1.y * second.col1.x + first.col2.y * second.col1.y + first.col3.y * second.col1.z + first.col4.y * second.col1.w,
				first.col1.z * second.col1.x + first.col2.z * second.col1.y + first.col3.z * second.col1.z + first.col4.z * second.col1.w,
				first.col1.w * second.col1.x + first.col2.w * second.col1.y + first.col3.w * second.col1.z + first.col4.w * second.col1.w
			},
			Vec4{
				first.col1.x * second.col2.x + first.col2.x * second.col2.y + first.col3.x * second.col2.z + first.col4.x * second.col2.w,
				first.col1.y * second.col2.x + first.col2.y * second.col2.y + first.col3.y * second.col2.z + first.col4.y * second.col2.w,
				first.col1.z * second.col2.x + first.col2.z * second.col2.y + first.col3.z * second.col2.z + first.col4.z * second.col2.w,
				first.col1.w * second.col2.x + first.col2.w * second.col2.y + first.col3.w * second.col2.z + first.col4.w * second.col2.w
			},
			Vec4{
				first.col1.x * second.col3.x + first.col2.x * second.col3.y + first.col3.x * second.col3.z + first.col4.x * second.col3.w,
				first.col1.y * second.col3.x + first.col2.y * second.col3.y + first.col3.y * second.col3.z + first.col4.y * second.col3.w,
				first.col1.z * second.col3.x + first.col2.z * second.col3.y + first.col3.z * second.col3.z + first.col4.z * second.col3.w,
				first.col1.w * second.col3.x + first.col2.w * second.col3.y + first.col3.w * second.col3.z + first.col4.w * second.col3.w
			},
			Vec4{
				first.col1.x * second.col4.x + first.col2.x * second.col4.y + first.col3.x * second.col4.z + first.col4.x * second.col4.w,
				first.col1.y * second.col4.x + first.col2.y * second.col4.y + first.col3.y * second.col4.z + first.col4.y * second.col4.w,
				first.col1.z * second.col4.x + first.col2.z * second.col4.y + first.col3.z * second.col4.z + first.col4.z * second.col4.w,
				first.col1.w * second.col4.x + first.col2.w * second.col4.y + first.col3.w * second.col4.z + first.col4.w * second.col4.w
			}
		};
	}
	static_assert(
		Mat4{
			Vec4{ 1.f, 2.f, 3.f, 4.f },
			Vec4{ 5.f, 6.f, 7.f, 8.f },
			Vec4{ 9.f, 10.f, 11.f, 12.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f }
		} *
		Mat4{
			Vec4{ 1.f, 2.f, 3.f, 4.f },
			Vec4{ 5.f, 6.f, 7.f, 8.f },
			Vec4{ 9.f, 10.f, 11.f, 12.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f }
		} ==
		Mat4{
			Vec4{ 90.f, 100.f, 110.f, 120.f },
			Vec4{ 202.f, 228.f, 254.f, 280.f },
			Vec4{ 314.f, 356.f, 398.f, 440.f },
			Vec4{ 426.f, 484.f, 542.f, 600.f }
		}
		);

	constexpr Vec4 operator*(Mat4 first, Vec4 second)
	{
		return Vec4{
			first.col1.x * second.x + first.col2.x * second.y + first.col3.x * second.z + first.col4.x * second.w,
			first.col1.y * second.x + first.col2.y * second.y + first.col3.y * second.z + first.col4.y * second.w,
			first.col1.z * second.x + first.col2.z * second.y + first.col3.z * second.z + first.col4.z * second.w,
			first.col1.w * second.x + first.col2.w * second.y + first.col3.w * second.z + first.col4.w * second.w
		};
	}
	static_assert(
		Mat4{
			Vec4{ 1.f, 2.f, 3.f, 4.f },
			Vec4{ 5.f, 6.f, 7.f, 8.f },
			Vec4{ 9.f, 10.f, 11.f, 12.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f }
		} * Vec4{ 1.f, 2.f, 3.f, 4.f } ==	Vec4{ 90.f, 100.f, 110.f, 120.f });

	constexpr Mat4 operator*(float first, Mat4 second)
	{
		return Mat4{
			first * second.col1,
			first * second.col2,
			first * second.col3,
			first * second.col4
		};
	}
	constexpr Mat4 operator*(Mat4 first, float second)
	{
		return operator*(second, first);
	}
	static_assert(
		-2.f *
		Mat4{
			Vec4{ 1.f, 2.f, 3.f, 4.f },
			Vec4{ 5.f, 6.f, 7.f, 8.f },
			Vec4{ 9.f, 10.f, 11.f, 12.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f }
		} ==
		Mat4{
			Vec4{ -2.f, -4.f, -6.f, -8.f },
			Vec4{ -10.f, -12.f, -14.f, -16.f },
			Vec4{ -18.f, -20.f, -22.f, -24.f },
			Vec4{ -26.f, -28.f, -30.f, -32.f }
		});
	static_assert(
		Mat4{
			Vec4{ 1.f, 2.f, 3.f, 4.f },
			Vec4{ 5.f, 6.f, 7.f, 8.f },
			Vec4{ 9.f, 10.f, 11.f, 12.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f }
		} * -2.f ==
		Mat4{
			Vec4{ -2.f, -4.f, -6.f, -8.f },
			Vec4{ -10.f, -12.f, -14.f, -16.f },
			Vec4{ -18.f, -20.f, -22.f, -24.f },
			Vec4{ -26.f, -28.f, -30.f, -32.f }
		});

	constexpr Mat4 operator/(Mat4 first, float second)
	{
		return Mat4{ first.col1 / second, first.col2 / second, first.col3 / second, first.col4 / second };
	}
	static_assert(
		Mat4{
			Vec4{ 1.f, 2.f, 3.f, 4.f },
			Vec4{ 5.f, 6.f, 7.f, 8.f },
			Vec4{ 9.f, 10.f, 11.f, 12.f },
			Vec4{ 13.f, 14.f, 15.f, 16.f }
		} / -0.5f ==
		Mat4{
			Vec4{ -2.f, -4.f, -6.f, -8.f },
			Vec4{ -10.f, -12.f, -14.f, -16.f },
			Vec4{ -18.f, -20.f, -22.f, -24.f },
			Vec4{ -26.f, -28.f, -30.f, -32.f }
		});

	constexpr Mat4 translate(Vec3 translation)
	{
		return Mat4{
			Vec4{ 1.f, 0.f, 0.f, 0.f },
			Vec4{ 0.f, 1.f, 0.f, 0.f },
			Vec4{ 0.f, 0.f, 1.f, 0.f },
			Vec4{ translation.x, translation.y, translation.z, 1.f }
		};
	}

	constexpr Mat4 scale(Vec3 scale)
	{
		return Mat4{
			Vec4{ scale.x, 0.f, 0.f, 0.f },
			Vec4{ 0.f, scale.y, 0.f, 0.f },
			Vec4{ 0.f, 0.f, scale.z, 0.f },
			Vec4{ 0.f, 0.f, 0.f, 1.f }
		};
	}

	inline Mat4 rotate(float angle, Vec3 axis)
	{
		if (axis.length() == 0.f)
		{
			return Mat4{
				Vec4{ 1.f, 0.f, 0.f, 0.f },
				Vec4{ 0.f, 1.f, 0.f, 0.f },
				Vec4{ 0.f, 0.f, 1.f, 0.f },
				Vec4{ 0.f, 0.f, 0.f, 1.f }
			};
		}
		Vec3 normAxis = axis.normalize();
		float cosAngle = std::cos(angle);
		float sinAngle = std::sin(angle);
		Mat4 rotationMatrix{
			Vec4{
				normAxis.x * normAxis.x * (1 - cosAngle) + cosAngle,
				normAxis.y * normAxis.x * (1 - cosAngle) + normAxis.z * sinAngle,
				normAxis.z * normAxis.x * (1 - cosAngle) - normAxis.y * sinAngle,
				0.f
			},
			Vec4{
				normAxis.x * normAxis.y * (1 - cosAngle) - normAxis.z * sinAngle,
				normAxis.y * normAxis.y * (1 - cosAngle) + cosAngle,
				normAxis.y * normAxis.z * (1 - cosAngle) + normAxis.x * sinAngle,
				0.f
			},
			Vec4{
				normAxis.x * normAxis.z * (1 - cosAngle) + normAxis.y * sinAngle,
				normAxis.y * normAxis.z * (1 - cosAngle) - normAxis.x * sinAngle,
				normAxis.z * normAxis.z * (1 - cosAngle) + cosAngle,
				0.f
			},
			Vec4{
				0.f, 0.f, 0.f, 1.f
			}
		};
		return rotationMatrix;
	}

	inline Mat4 pinhole(float focalLength, int width, int height)
	{
		float aspectRatio = static_cast<float>(width) / static_cast<float>(height);
		return Mat4{
			Vec4{ focalLength / aspectRatio, 0.f, 0.f, 0.f },
			Vec4{ 0.f, focalLength, 0.f, 0.f },
			Vec4{ 0.f, 0.f, 1.f, 1.f },
			Vec4{ 0.f, 0.f, 0.f, 0.f }
		};
	}

	inline Mat4 openGlProjection(float focalLength, int width, int height)
	{
		float aspectRatio = static_cast<float>(width) / static_cast<float>(height);
		float nearPlane = 0.1f;
		float farPlane = 100.f;

		return Mat4{
			Vec4{ focalLength / aspectRatio, 0.f, 0.f, 0.f },
			Vec4{ 0.f, focalLength, 0.f, 0.f },
			Vec4{ 0.f, 0.f, (nearPlane + farPlane) / (nearPlane - farPlane), 1.f },
			Vec4{ 0.f, 0.f, (2.f * nearPlane * farPlane) / (nearPlane - farPlane), 0.f }
		};
	}

	constexpr int clamp(int value, int min, int max)
	{
		if (value > max) {
			return max;
		}
		else if (value < min) {
			return min;
		}
		return value;
	}

	constexpr float clamp(float value, float min, float max)
	{
		if (value > max) {
			return max;
		}
		else if (value < min) {
			return min;
		}
		return value;
	}


	// ========================================================
	// Plane
	// ========================================================
	struct Plane
	{
		Vec4 normal;
		float distance;
	};


	// ========================================================
	// ScreenVertex
	// ========================================================
	struct ScreenVertex
	{
		Vec2 position;
		float depth;
	};


	// ========================================================
	// Color
	// ========================================================
	struct Color
	{
		float red;
		float green;
		float blue;

		Color()
		{
			red = 0.f;
			green = 0.f;
			blue = 0.f;
		}

		Color(float r, float g, float b) : red(r), green(g), blue(b) {};

		Color(int r, int g, int b)
		{
			red = static_cast<float>(r) / 255.f;
			green = static_cast<float>(g) / 255.f;
			blue = static_cast<float>(b) / 255.f;
		}

		uint32_t get()
		{
			int r = clamp(static_cast<int>(red * 255.f), 0, 255);
			int g = clamp(static_cast<int>(green * 255.f), 0, 255);
			int b = clamp(static_cast<int>(blue * 255.f), 0, 255);
			return (r << 16) | (g << 8) | b;
		}

		Color clamped()
		{
			return Color{
				clamp(red, 0.f, 1.f),
				clamp(green, 0.f, 1.f),
				clamp(blue, 0.f, 1.f)
			};
		}
	};

	constexpr uint32_t color(int red, int green, int blue)
	{
		red = clamp(red, 0, 255); green = clamp(green, 0, 255); blue = clamp(blue, 0, 255);
		return (red << 16) | (green << 8) | blue;
	}

	inline bool operator==(Color first, Color second)
	{
		return (first.red == second.red && first.green == second.green && first.blue == second.blue);
	}

	inline Color operator+(Color first, Color second)
	{
		return Color{
			first.red + second.red,
			first.green + second.green,
			first.blue + second.blue
		};
	}

	inline Color operator*(Color first, Color second)
	{
		return Color{
			first.red * second.red,
			first.green * second.green,
			first.blue * second.blue
		};
	}
	
	inline Color operator*(Color color, float value)
	{
		return Color{
			color.red * value,
			color.green * value,
			color.blue * value
		};
	}
	inline Color operator*(float value, Color color) { return (color * value); }
	inline Color operator*(Color color, int value) { return (color * static_cast<float>(value)); }
	inline Color operator*(int value, Color color) { return (color * static_cast<float>(value)); }
};
