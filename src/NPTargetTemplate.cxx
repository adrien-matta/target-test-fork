// C++ header
#include <fstream>
#include <limits>

#include "Randomize.hh"
using namespace CLHEP;

#include "NPTargetTemplate.h"

// std
#include <dlfcn.h>

// NPL
#include "NPInputParser.h"
#include "NPOptionManager.h"
using namespace std;
using namespace nptool::geant4;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
// Specific Method of this class
TargetTemplate::TargetTemplate() {
  m_TargetTemplateType             = true;
  m_TargetTemplateThickness        = 0;
  m_TargetTemplateAngle            = 0;
  m_TargetTemplateRadius           = 0;
  m_TargetTemplateDensity          = 0;
  m_TargetTemplateNbSlices         = 100.; // Number of sslices/steps by default
  m_TargetTemplateBackingThickness = 0;
}

////....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
TargetTemplate::~TargetTemplate() {}

////....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//// Inherite Method of Vdetector Class

//// Read stream at Configfile to pick-up parameters of detector (Position,...)
//// Called in DetecorConstruction::ReadDetextorConfiguration Method
void TargetTemplate::ReadConfiguration(nptool::InputParser parser) {
  auto starget_blocks = parser.GetAllBlocksWithToken("target");

  for (auto starget : starget_blocks) {
    cout << "////       TARGET      ////" << endl;
    cout << "//// Solid TargetTemplate found " << endl;
    vector<string> token = {"thickness", "radius", "angle", "x", "y", "z"};
    if (starget->HasTokenList(token)) {
      m_TargetTemplateThickness = starget->GetDouble("thickness", "micrometer");
      m_TargetTemplateAngle     = starget->GetDouble("angle", "deg");
      m_TargetTemplateRadius    = starget->GetDouble("radius", "mm");
      m_TargetTemplateX         = starget->GetDouble("x", "mm");
      m_TargetTemplateY         = starget->GetDouble("y", "mm");
      m_TargetTemplateZ         = starget->GetDouble("z", "mm");
      m_TargetTemplateType      = true;
      auto subblock     = starget->GetSubBlock("material");
      if (subblock.size() > 0) {
        std::cout << " material: " << std::endl;
        std::cout << " ";
        m_TargetTemplateMaterial = subblock[0]->GetString("name");
        std::cout << " ";
        m_TargetTemplateDensity = subblock[0]->GetDouble("density", "g/cm3");
      }
    } else {
      cout << "ERROR: TargetTemplate token list incomplete, check your input file"
           << endl;
      exit(1);
    }

    if (starget->HasToken("NbSlices"))
      m_TargetTemplateNbSlices = starget->GetInt("NbSlices");

    if (starget->HasToken("BackingMaterial")
        && starget->HasToken("BackingThickness")) {
      m_TargetTemplateBackingMaterial = starget->GetString("BackingMaterial");
      m_TargetTemplateBackingThickness
          = starget->GetDouble("BackingThickness", "micrometer");
    }
  }

  if (starget_blocks.size() > 1 /*|| ctarget_blocks.size() > 1*/) {
    cout << "ERROR: One and only one target shall be declared in your "
            "detector file "
         << endl;
    exit(1);
  }
}

////////////////////////////////////////////////////////////////////////////////
void TargetTemplate::InitSimulation(std::string simtype) {
  // store the loaded simulation
  m_simtype = simtype;

  // load the plugin
  auto handle = nptool::Application::GetApplication()->LoadPlugin(
      "target-template-" + m_simtype, true);

// build the class
#ifdef Geant4_FOUND
  auto func = (std::shared_ptr<nptool::geant4::VDetector> (*)())dlsym(
      handle, "ConstructDetectorSimulation");
  if (func)
    m_Geant4 = (*func)();
  else
    throw(nptool::Error("TargetTemplate", "Fail to load Geant4 module"));
#endif
}

void TargetTemplate::ConstructGeometry() {
#ifdef Geant4_FOUND
  if (m_Geant4) {
    // should load the library here and find the external constructor
    m_Geant4->ConstructDetector();
  }
#endif
}

extern "C" {
std::shared_ptr<nptool::VDetector> ConstructDetector() {
  return make_shared<nptool::geant4::TargetTemplate>();
};
}
