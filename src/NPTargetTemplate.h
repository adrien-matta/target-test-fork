#ifndef NPTargetTemplate_h
#define NPTargetTemplate_h 1

// C++ headers
#include <cmath>
#include <string>

// G4 header defining G4 types
#ifdef Geant4_FOUND
#include "NPG4VDetector.h"
#include "globals.hh"
#endif

// NPTool headers
#include "NPApplication.h"
#include "NPFunction.h"
#include "NPInputParser.h"
#include "NPVDetector.h"

using namespace CLHEP;

namespace nptool {
namespace geant4 {
class TargetTemplate : public nptool::VDetector {
public:
  TargetTemplate();
  ~TargetTemplate();

public: // inherrited from nptool::VPlugin
  std::vector<std::string> GetDependencies() { return {"root"}; };

public: // inherrited from nptool::VDetector
        //  Read stream at ConfigFile to pick-up parameters of detector
        //  (Position,...) using Token
  void ReadConfiguration(nptool::InputParser);

  //   Initialize the standard parameter for analysis
  //   ie: all channel enable, maximum multiplicity for strip = number of
  //   telescope
  void InitializeStandardParameter();

  //   Read the user configuration file; if no file found, load standard one
  void ReadAnalysisConfig();

  //  Add Parameter to the CalibrationManger
  void AddParameterToCalibrationManager() {};

  void InitializeDataInputConversion(std::shared_ptr<nptool::VDataInput>){};

  //  Activated associated Branches and link it to the private member
  //  DetectorData address In this method mother Branches (Detector) AND
  //  daughter leaf (fDetector_parameter) have to be activated
  void InitializeDataInputRaw(std::shared_ptr<nptool::VDataInput>){};

  //  Activated associated Branches and link it to the private member
  //  DetectorPhysics address In this method mother Branches (Detector) AND
  //  daughter leaf (parameter) have to be activated
  void InitializeDataInputPhysics(std::shared_ptr<nptool::VDataInput>){};

  //  Create associated branches and associated private member DetectorPhysics
  //  address
  void InitializeDataOutputRaw(std::shared_ptr<nptool::VDataOutput>){};

  //  Create associated branches and associated private member DetectorPhysics
  //  address
  void InitializeDataOutputPhysics(std::shared_ptr<nptool::VDataOutput>){};

  //  This method is called at each event read from the Input Tree. Aim is to
  //  build treat Raw dat in order to extract physical parameter.
  void BuildPhysicalEvent() {};
  //   Remove bad channel, calibrate the data and apply threshold
  void PreTreat() {};
  void ClearPreTreatedData() {}

  //  Those two method all to clear the Event Physics or Data
  void ClearEventPhysics() {};
  void ClearEventData() {};
  //   Read stream at Configfile to pick-up parameters of detector
  //   (Position,...) Called in DetecorConstruction::ReadDetextorConfiguration
  //   Method

  // simulation
public:
  void        InitSimulation(std::string simtype);
  void        ConstructGeometry();
  std::string m_simtype;

#ifdef Geant4_FOUND
private:
  std::shared_ptr<nptool::geant4::VDetector> m_Geant4;
#endif

public:
  //   method for debug purpose (still to be implemented)
  //   This method should check if the results of the beam interaction within
  //   the target (interaction coordinates) are well located inside the target
  //   volume
  bool IsInsideTargetTemplate() { return false; };

  // Used to simulate beam emmitance effect
  void RandomGaussian2D(double MeanX, double MeanY, double SigmaX,
                        double SigmaY, double& X, double& Y,
                        double NumberOfSigma = 10000);

public:
  double      GetTargetTemplateThickness() { return m_TargetTemplateThickness; }
  std::string GetTargetTemplateMaterial() { return m_TargetTemplateMaterial; }
  double      GetTargetTemplateRadius() { return m_TargetTemplateRadius; }
  double      GetTargetTemplateAngle() { return m_TargetTemplateAngle; }
  double      GetTargetTemplateX() { return m_TargetTemplateX; }
  double      GetTargetTemplateY() { return m_TargetTemplateY; }
  double      GetTargetTemplateZ() { return m_TargetTemplateZ; }
  double      GetTargetTemplateNbSlices() { return m_TargetTemplateNbSlices; }

public:
  // TargetTemplate type : true = normal ; false = cryo
  bool m_TargetTemplateType;

  // Standard parameter
  double      m_TargetTemplateThickness;
  double      m_TargetTemplateRadius;
  double      m_TargetTemplateAngle;
  std::string m_TargetTemplateMaterial;
  double      m_TargetTemplateNbSlices;
  std::string m_TargetTemplateBackingMaterial;
  double      m_TargetTemplateBackingThickness;
  double      m_TargetTemplateDensity;

  // Positioning
  double m_TargetTemplateX;
  double m_TargetTemplateY;
  double m_TargetTemplateZ;

};
} // namespace geant4
} // namespace nptool

#endif
