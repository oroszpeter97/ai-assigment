#pragma once
#include <vector>
#include <functional>
#include <string>
#include <math.h>
#include <stdexcept>
#include <random>

/**
 * @class Chromosome
 * @brief Represents a chromosome for genetic algorithms.
 */
class Chromosome {
public:
    /**
     * @brief Constructs a Chromosome with given genes and optional fitness.
     * @param genes Vector of gene values.
     * @param fitness Initial fitness value (default is 0.0).
     */
    Chromosome(const std::vector<double>& genes, double fitness = 0.0);

    /**
     * @brief Constructs a Chromosome with random genes within bounds.
     * @param lowerBound Lower bound for gene values.
     * @param upperBound Upper bound for gene values.
     * @param geneCount Number of genes.
     * @throws std::invalid_argument if lowerBound >= upperBound.
     * @throws std::invalid_argument if geneCount == 0.
     */
    Chromosome(double lowerBound, double upperBound, size_t geneCount);

    void UpdateFitness(double fitnessValue);

    /**
     * @brief Calculates the genetic distance to another chromosome.
     * @param other The other chromosome to compare with.
     * @return Genetic distance as a double.
     * @throws std::invalid_argument if chromosomes have different gene counts.
     */
    double GeneticsDistance(const Chromosome& other) const;

    /**
     * @brief Returns a string representation of the chromosome.
     * @return String describing the chromosome.
     */
    std::string ToString() const;

    /** @brief Gets the fitness value. */
    double GetFitness() const { return _fitness; }

    /** @brief Gets the gene count. */
    size_t GetGeneCount() const { return _geneCount; }
    
    /** @brief Gets the gene values. */
    std::vector<double> GetGenes() const { return _genes; }

    double GetGene(size_t index) const;

    void SetGene(size_t index, double value);

    double GetSelectionProbability() const { return _selectionProbability; }
    
    void SetSelectionProbability(double probability) { _selectionProbability = probability; }

private:
    std::vector<double> _genes;
    size_t _geneCount; 
    double _fitness;
    double _selectionProbability; 
};