#ifndef NPG4TargetTemplate_h
#define NPG4TargetTemplate_h 1

// C++ headers
#include <cmath>
#include <string>

// G4 header defining G4 types
#include "globals.hh"

// G4 headers
#include "G4Event.hh"
#include "G4LogicalVolume.hh"
#include "G4Material.hh"
#include "G4Polycone.hh"
#include "G4Tubs.hh"
#include "G4VFastSimulationModel.hh"

// NPTool headers
#include "NPApplication.h"
#include "NPFunction.h"
#include "NPG4VDetector.h"
#include "NPInputParser.h"

#include "NPTargetTemplate.h"

using namespace CLHEP;

namespace nptool {
  namespace geant4 {
    // namespace target {

    class G4TargetTemplate : public nptool::geant4::VDetector {
     public:
      G4TargetTemplate();
      ~G4TargetTemplate();

      // simulation
     public:
      // void ConstructDetector(G4LogicalVolume* world);
      void ConstructDetector();

     private:
      // std::shared_ptr<nptool::geant4::VDetector> m_Geant4;
      std::shared_ptr<nptool::geant4::TargetTemplate> m_target;

     public:
      //   method for debug purpose (still to be implemented)
      //   This method should check if the results of the beam interaction within
      //   the target (interaction coordinates) are well located inside the target
      //   volume
      bool IsInsideTargetTemplate() { return false; };

      // Used to simulate beam emmitance effect
      void RandomGaussian2D(double MeanX, double MeanY, double SigmaX, double SigmaY, double& X, double& Y,
                            double NumberOfSigma = 10000);

      void InitializeTargetTemplate();

     public:
      //   Return Material from the TargetTemplate Material Library
      G4Material* GetMaterialFromLibrary(G4String MaterialName, double density = 0);

     public:
      G4double GetTargetTemplateThickness() { return m_TargetTemplateThickness; }
      G4Material* GetTargetTemplateMaterial() { return m_TargetTemplateMaterial; }
      G4double GetTargetTemplateRadius() { return m_TargetTemplateRadius; }
      G4double GetTargetTemplateAngle() { return m_TargetTemplateAngle; }
      G4double GetTargetTemplateX() { return m_TargetTemplateX; }
      G4double GetTargetTemplateY() { return m_TargetTemplateY; }
      G4double GetTargetTemplateZ() { return m_TargetTemplateZ; }
      G4ThreeVector GetTargetTemplatePosition() { return G4ThreeVector(m_TargetTemplateX, m_TargetTemplateY, m_TargetTemplateZ); }
      G4double GetTargetTemplateNbSlices() { return m_TargetTemplateNbSlices; }
      G4Tubs* GetTargetTemplateSolid() { return m_TargetTemplateSolid; }
      G4LogicalVolume* GetTargetTemplateLogic() { return m_TargetTemplateLogic; }

     public:
      // TargetTemplate type : true = normal ; false = cryo
      // bool m_TargetTemplateType;

      // Solid and Logic Volume
      G4Tubs* m_TargetTemplateSolid;
      G4LogicalVolume* m_TargetTemplateLogic;
      G4Tubs* m_TargetTemplateBackingSolid;
      G4LogicalVolume* m_TargetTemplateBackingLogic;

      // Standard parameter
      G4double m_TargetTemplateThickness;
      G4double m_TargetTemplateRadius;
      G4double m_TargetTemplateAngle;
      G4Material* m_TargetTemplateMaterial;
      G4double m_TargetTemplateNbSlices;
      G4Material* m_TargetTemplateBackingMaterial;
      G4double m_TargetTemplateBackingThickness;
      G4double m_TargetTemplateDensity;

      // Positioning
      G4double m_TargetTemplateX;
      G4double m_TargetTemplateY;
      G4double m_TargetTemplateZ;

     private:
      // Region were reaction can occure:
      G4Region* m_ReactionRegion;
      std::vector<G4VFastSimulationModel*> m_ReactionModel;

     public: // Region were reaction can occure
      void SetReactionRegion();
      inline G4Region* GetReactionRegion() { return m_ReactionRegion; };
      inline G4LogicalVolume* GetLogicalVolume() { return m_TargetTemplateLogic; };

     private:
      static G4TargetTemplate* TargetTemplateInstance;

     public:
      static G4TargetTemplate* GetTargetTemplate() { return TargetTemplateInstance; }
    };
  } // namespace geant4
} // namespace nptool
// } // namespace target

#endif
