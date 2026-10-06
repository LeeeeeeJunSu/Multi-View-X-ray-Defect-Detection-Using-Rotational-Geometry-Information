#ifndef GUARD_GGEMS_SYSTEMS_GGEMSSYSTEM_HH
#define GUARD_GGEMS_SYSTEMS_GGEMSSYSTEM_HH

// ************************************************************************
// * This file is part of GGEMS.                                          *
// *                                                                      *
// * GGEMS is free software: you can redistribute it and/or modify        *
// * it under the terms of the GNU General Public License as published by *
// * the Free Software Foundation, either version 3 of the License, or    *
// * (at your option) any later version.                                  *
// *                                                                      *
// * GGEMS is distributed in the hope that it will be useful,             *
// * but WITHOUT ANY WARRANTY; without even the implied warranty of       *
// * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the        *
// * GNU General Public License for more details.                         *
// *                                                                      *
// * You should have received a copy of the GNU General Public License    *
// * along with GGEMS.  If not, see <https://www.gnu.org/licenses/>.      *
// *                                                                      *
// ************************************************************************

/*!
  \file GGEMSSystem.hh

  \brief Child GGEMS class managing detector system in GGEMS

  \author Julien BERT <julien.bert@univ-brest.fr>
  \author Didier BENOIT <didier.benoit@inserm.fr>
  \author LaTIM, INSERM - U1101, Brest, FRANCE
  \date Monday October 19, 2020
*/

#ifdef _MSC_VER
#pragma warning(disable: 4251) // Deleting warning exporting STL members!!!
#endif

#include "GGEMS/navigators/GGEMSNavigator.hh"

/*!
  \class GGEMSSystem
  \brief Child GGEMS class managing detector system in GGEMS
*/
class GGEMS_EXPORT GGEMSSystem : public GGEMSNavigator
{
  public:
    /*!
      \param system_name - name of the system
      \brief GGEMSSystem constructor
    */
    explicit GGEMSSystem(std::string const& system_name);

    /*!
      \brief GGEMSSystem destructor
    */
    virtual ~GGEMSSystem(void) override;

    /*!
      \fn GGEMSSystem(GGEMSSystem const& system) = delete
      \param system - reference on the GGEMS system
      \brief Avoid copy by reference
    */
    GGEMSSystem(GGEMSSystem const& system) = delete;

    /*!
      \fn GGEMSSystem& operator=(GGEMSSystem const& system) = delete
      \param system - reference on the GGEMS system
      \brief Avoid assignement by reference
    */
    GGEMSSystem& operator=(GGEMSSystem const& system) = delete;

    /*!
      \fn GGEMSSystem(GGEMSSystem const&& system) = delete
      \param system - rvalue reference on the GGEMS system
      \brief Avoid copy by rvalue reference
    */
    GGEMSSystem(GGEMSSystem const&& system) = delete;

    /*!
      \fn GGEMSSystem& operator=(GGEMSSystem const&& system) = delete
      \param system - rvalue reference on the GGEMS system
      \brief Avoid copy by rvalue reference
    */
    GGEMSSystem& operator=(GGEMSSystem const&& system) = delete;

    /*!
      \fn void SetNumberOfModules(GGsize const& n_module_x, GGsize const& n_module_y)
      \param n_module_x - Number of module in X (local axis of detector)
      \param n_module_y - Number of module in Y (local axis of detector)
      \brief set the number of module in X, Y of local axis of detector
    */
    void SetNumberOfModules(GGsize const& n_module_x, GGsize const& n_module_y);

    /*!
      \fn void SetNumberOfDetectionElementsInsideModule(GGsize const& n_detection_element_x, GGsize const& n_detection_element_y, GGsize const& n_detection_element_z)
      \param n_detection_element_x - Detection element in X
      \param n_detection_element_y - Detection element in Y
      \param n_detection_element_z - Detection element in Z
      \brief set the number of detection elements in X and Y and Z
    */
    void SetNumberOfDetectionElementsInsideModule(GGsize const& n_detection_element_x, GGsize const& n_detection_element_y, GGsize const& n_detection_element_z);

    /*!
      \fn void SetSizeOfDetectionElements(GGfloat const& size_of_detection_element_x, GGfloat const& size_of_detection_element_y, GGfloat const& size_of_detection_element_z, std::string const& unit)
      \param size_of_detection_element_x - Detection element in X axis
      \param size_of_detection_element_y - Detection element in Y axis
      \param size_of_detection_element_z - Detection element in Z axis
      \param unit - unit of detection element
      \brief set the detection elements in each direction
    */
    void SetSizeOfDetectionElements(GGfloat const& size_of_detection_element_x, GGfloat const& size_of_detection_element_y, GGfloat const& size_of_detection_element_z, std::string const& unit = "mm");

    /*!
      \fn void StoreScatter(bool const& is_scatter)
      \param is_scatter - true to store scatter image
      \brief set to true to activate scatter registration
    */
    void StoreScatter(bool const& is_scatter);

    /*!
      \fn void StoreProcessEnergy(bool const& is_process_energy)
      \param is_process_energy - true to store per-process energy images
      \brief set to true to activate per-process energy (keV) registration (RigelSim extension)
    */
    void StoreProcessEnergy(bool const& is_process_energy);

    /*!
      \fn void SetGlobalSystemPosition(GGfloat const& global_system_position_x, GGfloat const& global_system_position_y, GGfloat const& global_system_position_z, std::string const& unit = "mm")
      \param global_system_position_x - global system position in X
      \param global_system_position_y - global system position in Y
      \param global_system_position_z - global system position in Z
      \param unit - unit of the distance
      \brief set the global system position in X, Y and Z
    */
    void SetGlobalSystemPosition(GGfloat const& global_system_position_x, GGfloat const& global_system_position_y, GGfloat const& global_system_position_z, std::string const& unit = "mm");

    /*!
      \fn void SaveResults(void) override
      \brief save all results from solid
    */
    void SaveResults(void) override;

    /*!
      \fn void GetDetectorDimensions(GGsize* nx, GGsize* ny, GGsize* nz) const
      \param nx - output, total number of pixels in X (modules_x * elements_x)
      \param ny - output, total number of pixels in Y (modules_y * elements_y)
      \param nz - output, total number of pixels in Z (elements_z)
      \brief get total detector pixel dimensions, matching the MHD output of SaveResults (RigelSim extension)
    */
    void GetDetectorDimensions(GGsize* nx, GGsize* ny, GGsize* nz) const;

    /*!
      \fn void GetProcessEnergyImage(GGsize const& channel, GGfloat* output)
      \param channel - process channel: 0=primary, 1=compton, 2=rayleigh, 3=photoelectric
      \param output - caller-allocated buffer of nx*ny*nz GGfloat, filled with keV energy image
      \brief host readback of a per-process energy image. Same semantics as the MHD
             written by SaveResults: summed over activated devices, module-assembled
             pixel order (RigelSim extension)
    */
    void GetProcessEnergyImage(GGsize const& channel, GGfloat* output);

    /*!
      \fn void GetHistogramImage(GGint* output)
      \param output - caller-allocated buffer of nx*ny*nz GGint, filled with photon counts
      \brief host readback of the count histogram, same semantics as the MHD written
             by SaveResults (RigelSim extension)
    */
    void GetHistogramImage(GGint* output);

  protected:
    /*!
      \fn void CheckParameters(void) const override
      \brief checking parameters
    */
    virtual void CheckParameters(void) const override;

  protected:
    GGsize2 number_of_modules_xy_; /*!< Number of the detection modules */
    GGsize3 number_of_detection_elements_inside_module_xyz_; /*!< Number of virtual elements (X,Y,Z) in a module */
    GGfloat3 size_of_detection_elements_xyz_; /*!< Size of pixel in each direction */
    bool is_scatter_; /*!< Boolean storing scatter infos */
    bool is_process_energy_ = false; /*!< Boolean storing per-process energy infos (RigelSim extension) */
    GGfloat3 global_system_position_xyz_; /*!< Global position of the system in X, Y and Z */
};

#endif // End of GUARD_GGEMS_SYSTEMS_GGEMSSYSTEM_HH
