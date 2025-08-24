//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
/// \file electromagnetic/TestEm17/src/DetectorMessenger.cc
/// \brief Implementation of the DetectorMessenger class
//
//
//
//

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "DetectorMessenger.hh"
#include "DetectorConstruction.hh"

#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UIdirectory.hh"

DetectorMessenger::DetectorMessenger(DetectorConstruction* Det)
  : G4UImessenger(),
    fDetector(Det),
    fTestemDir(0),
    fDetDir(0),
    fMaterCmd(0),
    fSizeCmd(0),
    fUpdateCmd(0),
    fWorldSizeCmd(0)
{
  fTestemDir = new G4UIdirectory("/testem/");
  fTestemDir->SetGuidance("Commands specific to this example.");

  fDetDir = new G4UIdirectory("/testem/det/");
  fDetDir->SetGuidance("Detector construction controls.");

  // Material selection: supports NIST (e.g. G4_Fe) and user-defined (e.g. InGaAs).
  fMaterCmd = new G4UIcmdWithAString("/testem/det/setMat", this);
  fMaterCmd->SetGuidance("Select detector material.");
  fMaterCmd->SetGuidance("Accepts NIST names (e.g. G4_Fe) and user-defined names (e.g. InGaAs).");
  fMaterCmd->SetParameterName("choice", false);
  fMaterCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

  // Detector size (full edge length). Auto-rebuild after setting.
  fSizeCmd = new G4UIcmdWithADoubleAndUnit("/testem/det/setSize", this);
  fSizeCmd->SetGuidance("Set detector cube size (edge length). Geometry will be rebuilt.");
  fSizeCmd->SetParameterName("Size", false);
  fSizeCmd->SetRange("Size>0.");
  fSizeCmd->SetUnitCategory("Length");
  fSizeCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

  // NEW: World size (full edge length). Auto-rebuild after setting.
  fWorldSizeCmd = new G4UIcmdWithADoubleAndUnit("/testem/det/setWorldSize", this);
  fWorldSizeCmd->SetGuidance("Set world cube size (edge length). Geometry will be rebuilt.");
  fWorldSizeCmd->SetParameterName("WorldSize", false);
  fWorldSizeCmd->SetRange("WorldSize>0.");
  fWorldSizeCmd->SetUnitCategory("Length");
  fWorldSizeCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

  // Manual rebuild (optional if you prefer explicit control).
  fUpdateCmd = new G4UIcmdWithoutParameter("/testem/det/update", this);
  fUpdateCmd->SetGuidance("Rebuild geometry now.");
  fUpdateCmd->AvailableForStates(G4State_Idle);
}

DetectorMessenger::~DetectorMessenger()
{
  delete fMaterCmd;
  delete fSizeCmd;
  delete fWorldSizeCmd;  // NEW
  delete fUpdateCmd;
  delete fDetDir;
  delete fTestemDir;
}

void DetectorMessenger::SetNewValue(G4UIcommand* command, G4String newValue)
{
  if (command == fMaterCmd) {
    // Detector material is applied immediately via LV->SetMaterial()
    fDetector->SetMaterial(newValue);
  }

  if (command == fSizeCmd) {
    fDetector->SetSize(fSizeCmd->GetNewDoubleValue(newValue));
    fDetector->UpdateGeometry();
  }

  if (command == fWorldSizeCmd) {
    fDetector->SetWorldSize(fWorldSizeCmd->GetNewDoubleValue(newValue));
    fDetector->UpdateGeometry();
  }

  if (command == fUpdateCmd) {
    fDetector->UpdateGeometry();
  }
}
