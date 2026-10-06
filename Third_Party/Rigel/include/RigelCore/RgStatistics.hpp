#pragma once
#include <algorithm>
#include <numeric>



namespace rg
{
	template <typename T>
	double mean(const std::vector<T>& v)
	{
		return std::accumulate(v.begin(), v.end(), 0.0) / v.size();
	}

	template <typename T>
	double variance(const std::vector<T>& v)
	{
		double M = 0.0;
		double M2 = 0.0;
		int n = 0;

		// calculate mean and variance using on-line algorithm
		for (T x : v) {
			n++;
			double delta = x - M;
			M += delta / n;
			double delta2 = x - M;
			M2 += delta * delta2;
		}
		return M2 / n; // calculate variance
	}

	template <typename T>
	double stddev(const std::vector<T>& v){return std::sqrt(rg::variance(v));}


	template <typename T>
	rg::double2 mean_stddev(const std::vector<T>& v)
	{
		double m = mean(v);
		std::vector<double> diff(v.size());
		std::transform(v.begin(), v.end(), diff.begin(), [m](double x) { return x - m; });
		return rg::double2(m, ::sqrt(std::inner_product(diff.begin(), diff.end(), diff.begin(), 0.0) / v.size()));
	}



	template<typename T>
	T median(std::vector<T> vec) 
	{
		size_t n = vec.size() / 2;
		std::nth_element(vec.begin(), vec.begin() + n, vec.end());
		if (vec.size() % 2 == 1) {
			return vec[n];
		}
		else {
			auto max_it = std::max_element(vec.begin(), vec.begin() + n);
			return T((*max_it + vec[n]) / 2.0);
		}
	}


	// --------------------------------------------
	// 1D k-means (v축에 대해 k개 클러스터로 나누기)
	// --------------------------------------------
	// 간단한 1D k-means (k 고정, 최대 반복) : 좌표 jitter를 k개 중심으로 뭉쳐 행/열 라벨링
	RIGELCORE_API std::vector<int> kmeans1D(const std::vector<double>& data, int k, int iters = 20);

	RIGELCORE_API void kmeans1D(const std::vector<double>& data, int k,
		std::vector<double>& centers, std::vector<int>& labels, int max_iters = 20);


	RIGELCORE_API int getRandomNumber(int minVal, int maxVal);
	RIGELCORE_API double getRandomNumber(double minVal, double maxVal);
}
