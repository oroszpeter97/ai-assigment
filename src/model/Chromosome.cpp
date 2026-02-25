#include "model/Chromosome.hpp"
#include <sstream>
#include <iomanip>

Chromosome::Chromosome(const std::vector<double>& genes, double fitness)
    : _genes(genes), _fitness(fitness), _geneCount(genes.size()), _selectionProbability(1.0) {}

Chromosome::Chromosome(double lowerBound, double upperBound, size_t geneCount)
    : _fitness(0.0), _geneCount(geneCount), _selectionProbability(1.0) {
    if (lowerBound >= upperBound) throw std::invalid_argument("Invalid bounds!");
    if (geneCount == 0) throw std::invalid_argument("Gene count must be greater than zero!");

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(lowerBound, upperBound);

    _genes.reserve(geneCount);
    for (size_t i = 0; i < geneCount; ++i) {
        _genes.push_back(dis(gen));
    }
}

void Chromosome::UpdateFitness(double fitnessValue) {
    _fitness = fitnessValue;
}

double Chromosome::GeneticsDistance(const Chromosome& other) const {
    if (_genes.size() != other._genes.size()) throw std::invalid_argument("Chromosomes have different gene counts!");

    double distance = 0.0;
    for (size_t i = 0; i < _genes.size(); ++i) {
        distance += std::pow(_genes[i] - other._genes[i], 2);
    }
    return std::sqrt(distance);
}

std::string Chromosome::ToString() const {
    std::string result = "Chromosome(Genes: [";
    for (size_t i = 0; i < _genes.size(); ++i) {
        result += std::to_string(_genes[i]);
        if (i < _genes.size() - 1) {
            result += ", ";
        }
    }
    // format selection probability using scientific notation for better readability of very small values
    std::ostringstream probOss;
    probOss << std::scientific << std::setprecision(8) << _selectionProbability;
    result += "], Fitness: " + std::to_string(_fitness) + ", Selection Probability: " + probOss.str() + ")";
    return result;
}

double Chromosome::GetGene(size_t index) const {
    if (index >= _genes.size()) throw std::out_of_range("Gene index out of range!");

    return _genes[index];
}

void Chromosome::SetGene(size_t index, double value) {
    if (index >= _genes.size()) throw std::out_of_range("Gene index out of range!");

    _genes[index] = value;
}