// C++ header
#include <fstream>
#include <limits>

// G4
#include "G4Colour.hh"
#include "G4Element.hh"
#include "G4ElementTable.hh"
#include "G4EmCalculator.hh"
#include "G4FastSimulationManager.hh"
#include "G4Material.hh"
#include "G4MaterialTable.hh"
#include "G4PVPlacement.hh"
#include "G4ParticleDefinition.hh"
#include "G4ParticleTable.hh"
#include "G4RegionStore.hh"
#include "G4RotationMatrix.hh"
#include "G4RunManager.hh"
#include "G4SubtractionSolid.hh"
#include "G4Tubs.hh"
#include "G4UserLimits.hh"
#include "G4VPhysicalVolume.hh"
#include "G4VisAttributes.hh"
#include "Randomize.hh"
using namespace CLHEP;

// npgeant4
#include "NPG4MaterialManager.h"
#include "NPG4Session.h"
#include "NPG4TargetTemplate.h"

// std
#include <dlfcn.h>

// NPL
#include "NPInputParser.h"
#include "NPOptionManager.h"
using namespace std;
using namespace nptool::geant4;
// using namespace target;

G4TargetTemplate* G4TargetTemplate::TargetTemplateInstance = 0;
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
// Specific Method of this class
G4TargetTemplate::G4TargetTemplate() {
  m_target =
      std::dynamic_pointer_cast<nptool::geant4::TargetTemplate>(nptool::Application::GetApplication()->GetDetector("target"));
  InitializeTargetTemplate();
}

////....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
G4TargetTemplate::~G4TargetTemplate() {
  unsigned int size = m_ReactionModel.size();
  for (unsigned int i = 0; i < size; i++) {
    delete m_ReactionModel[i];
  }
  m_ReactionModel.clear();
}

void G4TargetTemplate::InitializeTargetTemplate() {

  if (m_target->m_TargetTemplateType) { // standard target
    // Standard parameter
    m_TargetTemplateThickness = m_target->m_TargetTemplateThickness;
    m_TargetTemplateRadius = m_target->m_TargetTemplateRadius;
    m_TargetTemplateAngle = m_target->m_TargetTemplateAngle;
    m_TargetTemplateNbSlices = m_target->m_TargetTemplateNbSlices;

    m_TargetTemplateBackingThickness = m_target->m_TargetTemplateBackingThickness;

    m_TargetTemplateMaterial = GetMaterialFromLibrary(m_target->m_TargetTemplateMaterial, m_target->m_TargetTemplateDensity);
    if (m_TargetTemplateBackingThickness > 0)
      m_TargetTemplateBackingMaterial = GetMaterialFromLibrary(m_target->m_TargetTemplateBackingMaterial);
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
G4Material* G4TargetTemplate::GetMaterialFromLibrary(G4String MaterialName, double density) {
  return nptool::geant4::MaterialManager::GetMaterialManager()->GetMaterialFromLibrary(MaterialName, density);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
// Construct detector and inialise sensitive part.
// Called After DetecorConstruction::AddDetector Method
// void G4TargetTemplate::ConstructDetector(G4LogicalVolume* world) {
void G4TargetTemplate::ConstructDetector() {
  auto g4session = nptool::geant4::Session::GetSession();
  auto world = g4session->GetWorldLogicalVolume();

  if (m_target->m_TargetTemplateType) { // case of standard target
    if (m_TargetTemplateThickness > 0) {
      m_TargetTemplateSolid = new G4Tubs("solidTargetTemplate", 0, m_TargetTemplateRadius, 0.5 * m_TargetTemplateThickness, 0 * deg, 360 * deg);
      m_TargetTemplateLogic = new G4LogicalVolume(m_TargetTemplateSolid, m_TargetTemplateMaterial, "logicTargetTemplate");

      if (m_TargetTemplateBackingThickness > 0) {
        m_TargetTemplateBackingSolid =
            new G4Tubs("solidTargetTemplateBacking", 0, m_TargetTemplateRadius, 0.5 * m_TargetTemplateBackingThickness, 0 * deg, 360 * deg);
        m_TargetTemplateBackingLogic = new G4LogicalVolume(m_TargetTemplateBackingSolid, m_TargetTemplateBackingMaterial, "logicTargetTemplateBacking");
      }
      // rotation of target
      G4RotationMatrix* rotation = new G4RotationMatrix();
      rotation->rotateY(m_TargetTemplateAngle);

      new G4PVPlacement(rotation, G4ThreeVector(m_TargetTemplateX, m_TargetTemplateY, m_TargetTemplateZ), m_TargetTemplateLogic, "TargetTemplate", world, false,
                        0);

      G4VisAttributes* TargetTemplateVisAtt = new G4VisAttributes(G4Colour(1, 0.4, 0.4));
      m_TargetTemplateLogic->SetVisAttributes(TargetTemplateVisAtt);

      if (m_TargetTemplateBackingThickness > 0) {
        new G4PVPlacement(
            rotation,
            G4ThreeVector(m_TargetTemplateX, m_TargetTemplateY, m_TargetTemplateZ + m_TargetTemplateThickness * 0.5 + m_TargetTemplateBackingThickness * 0.5),
            m_TargetTemplateBackingLogic, "TargetTemplateBacking", world, false, 0);
        G4VisAttributes* TargetTemplateBackingVisAtt = new G4VisAttributes(G4Colour(0.5, 0.5, 0));
        m_TargetTemplateBackingLogic->SetVisAttributes(TargetTemplateBackingVisAtt);
      }
    }
  }
  SetReactionRegion();
}
////....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
void G4TargetTemplate::SetReactionRegion() {
  // Use the store to insure the Region is the same in here and in VPhysicsList
  m_ReactionRegion = G4RegionStore::GetInstance()->FindOrCreateRegion("NPFastProcess");
  m_ReactionRegion->AddRootLogicalVolume(m_TargetTemplateLogic);
  m_ReactionRegion->SetUserLimits(new G4UserLimits(m_TargetTemplateThickness / m_TargetTemplateNbSlices));
}

extern "C" {
std::shared_ptr<nptool::geant4::VDetector> ConstructDetectorSimulation() {
  return make_shared<nptool::geant4::G4TargetTemplate>();
};
}
