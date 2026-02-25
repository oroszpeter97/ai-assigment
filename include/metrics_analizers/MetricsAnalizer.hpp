#pragma once

#include "metrics_analizers/IMetricsAnalizer.hpp"

#include <vector>
#include <string>
#include <fstream>

class MetricsAnalizer : public IMetricsAnalizer
{
public:
    MetricsAnalizer() = default;

    void cleanup() override;
    void addGenerationData(Population population, IFitnessEvaluator& fitnessEvaluator, ISelector& selector, size_t numOfGenerations) override;
    void exportMetrics(const std::string& filename) override;
};