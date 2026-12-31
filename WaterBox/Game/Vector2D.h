#pragma once


template <typename T>
class Vector2D
{
public:
	Vector2D(const size_t sizX, const size_t sizY) :SizeX(sizX), SizeY(sizY), Field(sizX* sizY)
	{}
	Vector2D(const size_t sizX, const size_t sizY, const T value) :SizeX(sizX), SizeY(sizY), Field(sizX* sizY, value)
	{}
	Vector2D() = default;

	inline T& Get(const size_t x, const size_t y) {
		if (x >= SizeX || y >= SizeY)
			throw std::out_of_range("Index out of bounds");

		return Field[x + y * SizeX];
	}

	inline T& Get(const size_t index) {
		if (index >= SizeX * SizeY)
			throw std::out_of_range("Index out of bounds");

		return Field[index];
	}

	inline T& operator()(const size_t x, const size_t y) noexcept {
		return Field[x + y * SizeX];
	}

	inline T& operator()(const size_t index) noexcept {
		return Field[index];
	}

	inline size_t GetIndex (const size_t x, const size_t y) const noexcept {
		return x + y * SizeX;
	}

	const inline T& operator()(const size_t x, const size_t y) const noexcept {
		return Field[x + y * SizeX];
	}

	void resize(const size_t sizX, const size_t sizY) {
		SizeX = sizX;
		SizeY = sizY;
		Field.resize(sizX * sizY);
	}

	void resize(const size_t sizX, const size_t sizY, const T value) {
		SizeX = sizX;
		SizeY = sizY;
		Field.resize(sizX * sizY, value);
	}

	const inline std::vector <T>& GetVector()	const {
		return Field;
	}
	inline std::vector <T>& GetVector() {
		return Field;
	}
private:
	size_t SizeX = 0, SizeY = 0;
	std::vector <T> Field;
};