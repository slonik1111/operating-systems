#include "sse.h"
#include <immintrin.h>
#include <iostream>
// Your code here

struct OptimizedModel{
    std::vector<int> index;
    std::vector<float> threshold;
    std::vector<float> value;
};

std::shared_ptr<OptimizedModel> Optimize(const Model& model) {
    auto optimizedModel = std::make_shared<OptimizedModel>();
    optimizedModel->index.reserve(model.size());
    optimizedModel->threshold.reserve(model.size());
    optimizedModel->value.reserve(model.size());
    for (auto& in : model) {
        optimizedModel->index.emplace_back(in.index);
        optimizedModel->threshold.emplace_back(in.threshold);
        optimizedModel->value.emplace_back(in.value);
    }
    return optimizedModel;
}

double ApplyOptimizedModel(const OptimizedModel& model, const std::vector<float>& features) {
    size_t N = model.index.size() / 4;

    __m128* ptr = (__m128*)model.threshold.data();
    __m128i* ptr1 = (__m128i*)model.index.data();
    __m128* ptr2 = (__m128*)model.value.data();
    double sum;
    __m128 x = {0, 0, 0, 0};
    float trans[4];
    for (size_t i = 0; i < N; ++i, ++ptr, ++ptr1, ++ptr2) {
        trans[0] = features[i * 4]; trans[1] = features[i * 4 + 1]; trans[2] = features[i * 4 + 2]; trans[3] = features[i * 4 + 3];
        __m128* transformed = (__m128*)trans;
        __m128 compared = _mm_cmpgt_ps(*transformed, *ptr);
        __m128 result = _mm_mul_ps(compared, *ptr2);
        x = _mm_add_ps(x, result);
    }
    float ans[4];
    _mm_store_ps(ans, x);
    sum = (double)ans[0] + (double)ans[1] + (double)ans[2] + (double)ans[3];
    for (size_t i = N * 4; i < model.index.size(); ++i) {
        if (features[model.index[i]] > model.threshold[i]) {
            sum += model.value[i];
        }
    }
    return sum;
}
