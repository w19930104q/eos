/*
 * eos - A 3D Morphable Model fitting library written in modern C++11/14.
 *
 * File: include/eos/fitting/FittingResult.hpp
 *
 * Copyright 2016 Patrik Huber
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#pragma once

#ifndef EOS_FITTINGRESULT_HPP
#define EOS_FITTINGRESULT_HPP

#include "eos/fitting/RenderingParameters.hpp"

#include "cereal/cereal.hpp"
#include "cereal/types/vector.hpp"
#include "cereal/archives/binary.hpp"

#include <vector>
#include <fstream>
#include <string>
#include <stdexcept>

namespace eos {
namespace fitting {

/**
 * @brief A struct holding the result from a fitting.
 *
 * Holds the parameters to store and reproduce a shape fitting result:
 * Rendering parameters, PCA shape and expression coefficients.
 */
struct FittingResult
{
    RenderingParameters rendering_parameters;
    std::vector<float> pca_shape_coefficients;
    std::vector<float> expression_coefficients;

    friend class cereal::access;
    /**
     * Serialises this class using cereal.
     *
     * @param[in] archive The archive to serialise to (or to serialise from).
     */
    template <class Archive>
    void serialize(Archive& archive)
    {
        archive(CEREAL_NVP(rendering_parameters), CEREAL_NVP(pca_shape_coefficients),
                CEREAL_NVP(expression_coefficients));
    };
};

/**
 * Helper method to load a FittingResult from a cereal::BinaryInputArchive.
 *
 * @param[in] filename Filename to load from.
 * @return The loaded FittingResult.
 * @throw std::runtime_error When the file given in \c filename fails to be opened.
 */
inline FittingResult load_fitting_result(std::string filename)
{
    FittingResult fitting_result;
    std::ifstream file(filename, std::ios::binary);
    if (!file)
    {
        throw std::runtime_error("Error opening given file: " + filename);
    }
    cereal::BinaryInputArchive input_archive(file);
    input_archive(fitting_result);
    return fitting_result;
};

/**
 * Helper method to save a FittingResult as a cereal::BinaryOutputArchive.
 *
 * @param[in] fitting_result The fitting result to save.
 * @param[in] filename Filename to save to.
 * @throw std::runtime_error When the file given in \c filename fails to be created.
 */
inline void save_fitting_result(FittingResult fitting_result, std::string filename)
{
    std::ofstream file(filename, std::ios::binary);
    if (!file)
    {
        throw std::runtime_error("Error creating given file: " + filename);
    }
    cereal::BinaryOutputArchive output_archive(file);
    output_archive(fitting_result);
};

} /* namespace fitting */
} /* namespace eos */

#endif /* EOS_FITTINGRESULT_HPP */
