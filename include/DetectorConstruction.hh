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
/// \file electromagnetic/TestEm17/include/DetectorConstruction.hh
/// \brief Definition of the DetectorConstruction class
//
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#ifndef DetectorConstruction_h
#define DetectorConstruction_h 1

#include "G4VUserDetectorConstruction.hh"
#include "globals.hh"

class G4LogicalVolume;
class G4VPhysicalVolume;
class G4Material;
class DetectorMessenger;

class DetectorConstruction : public G4VUserDetectorConstruction
{
  public:
    DetectorConstruction();
    ~DetectorConstruction() override;

  public:
    G4VPhysicalVolume* Construct() override;

    // existing public controls (kept)
    void SetSize(G4double);                     // detector cube edge
    void SetMaterial(const G4String&);          // detector material
    void UpdateGeometry();

    // NEW: optional world-size control (edge)
    void SetWorldSize(G4double value) { fWorldSize = value; }

    // Accessors (expanded)
    const G4VPhysicalVolume* GetWorld()   const { return fWorldPV; }
    G4double                 GetSize()    const { return fBoxSize; }
    const G4Material*        GetMaterial()const { return fMaterial; }

    // NEW: expose detector LV so SteppingAction can identify “inside detector”
    G4LogicalVolume*         GetDetectorLV() const { return fDetLV; }

    void PrintParameters();

  private:
    // geometry build helpers
    void DefineMaterials();
    G4VPhysicalVolume* ConstructVolumes();

  private:
    // sizes (full edge lengths)
    G4double fWorldSize;              // world cube edge
    G4double fBoxSize;                // detector cube edge

    // materials
    G4Material* fWorldMaterial;       // world (vacuum)
    G4Material* fMaterial;            // detector material

    // geometry handles
    G4LogicalVolume*   fWorldLV;
    G4VPhysicalVolume* fWorldPV;
    G4LogicalVolume*   fDetLV;
    G4VPhysicalVolume* fDetPV;

    // UI
    DetectorMessenger* fDetectorMessenger;
};

#endif
