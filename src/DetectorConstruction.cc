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
/// \file electromagnetic/TestEm17/src/DetectorConstruction.cc
/// \brief Implementation of the DetectorConstruction class
//
//
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "DetectorConstruction.hh"
#include "DetectorMessenger.hh"

#include "G4Box.hh"
#include "G4GeometryManager.hh"
#include "G4LogicalVolume.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4PVPlacement.hh"
#include "G4PhysicalConstants.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4RunManager.hh"
#include "G4SolidStore.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"

DetectorConstruction::DetectorConstruction()
  : G4VUserDetectorConstruction(),
    fWorldSize(3.0 * m),        // NEW: big world by default
    fBoxSize(0.5 * m),          // detector cube default
    fWorldMaterial(nullptr),
    fMaterial(nullptr),
    fWorldLV(nullptr), fWorldPV(nullptr),
    fDetLV(nullptr),   fDetPV(nullptr),
    fDetectorMessenger(nullptr)
{
  DefineMaterials();

  // world material (vacuum). Prefer NIST "G4_Galactic" if available.
  fWorldMaterial = G4NistManager::Instance()->FindOrBuildMaterial("G4_Galactic");
  if (!fWorldMaterial) {
    // fallback to custom "galactic" defined below
    fWorldMaterial = G4Material::GetMaterial("galactic", /*warning*/ false);
  }

  // detector material default (you can switch to "InGaAs" via macro)
  SetMaterial("G4_Fe");

  // UI messenger
  fDetectorMessenger = new DetectorMessenger(this);
}

DetectorConstruction::~DetectorConstruction()
{
  delete fDetectorMessenger;
}

G4VPhysicalVolume* DetectorConstruction::Construct()
{
  return ConstructVolumes();
}

void DetectorConstruction::DefineMaterials()
{
  // ---- Elements ----
  G4double z, a;
  G4Element* C  = new G4Element("Carbon",    "C",  z =  6., a = 12.01 * g/mole);
  G4Element* N  = new G4Element("Nitrogen",  "N",  z =  7., a = 14.01 * g/mole);
  G4Element* O  = new G4Element("Oxygen",    "O",  z =  8., a = 16.00 * g/mole);
  G4Element* Ca = new G4Element("Calcium",   "Ca", z = 20., a = 40.08 * g/mole);
  G4Element* H  = new G4Element("Hydrogen",  "H",  z =  1., a =  1.01 * g/mole);
  G4Element* I  = new G4Element("Iodine",    "I",  z = 53., a =126.90 * g/mole);

  // NEW: In, Ga, As for InGaAs
  G4Element* In = new G4Element("Indium",    "In", z = 49., a =114.82 * g/mole);
  G4Element* Ga = new G4Element("Gallium",   "Ga", z = 31., a = 69.72 * g/mole);
  G4Element* As = new G4Element("Arsenic",   "As", z = 33., a = 74.92 * g/mole);

  // ---- Materials ----
  G4double density; G4int ncomponents, natoms; G4double fractionmass;

  new G4Material("galactic", z = 1., a = 1.01 * g/mole, universe_mean_density,
                 kStateGas, 2.73 * kelvin, 3.e-18 * pascal);

  G4Material* Air = new G4Material("Air", density = 1.290 * mg/cm3, ncomponents = 2);
  Air->AddElement(N, fractionmass = 70. * perCent);
  Air->AddElement(O, fractionmass = 30. * perCent);

  G4Material* CaCO3 = new G4Material("CaCO3", density = 2.80 * g/cm3, ncomponents = 3);
  CaCO3->AddElement(Ca, natoms = 1);
  CaCO3->AddElement(C,  natoms = 1);
  CaCO3->AddElement(O,  natoms = 3);

  new G4Material("Carbon", z =  6., a = 12.01 * g/mole, density = 2.265 * g/cm3);
  new G4Material("Iron",   z = 26., a = 55.85 * g/mole, density = 7.870 * g/cm3);
  new G4Material("Tin",    z = 50., a =118.70 * g/mole, density = 7.310 * g/cm3);

  G4Material* HI = new G4Material("HI", density = 2.8 * g/cm3, ncomponents = 2);  // -35 oC
  HI->AddElement(H, natoms = 1);
  HI->AddElement(I, natoms = 1);

  // NEW: InGaAs (In0.53 Ga0.47 As), density = 5.47 g/cm3
  {
    G4Material* InGaAs = new G4Material("InGaAs", 5.67 * g/cm3, ncomponents = 3);
    InGaAs->AddElement(In, 53);
    InGaAs->AddElement(Ga, 47);
    InGaAs->AddElement(As, 100);
  }

  G4cout << *(G4Material::GetMaterialTable()) << G4endl;
}

G4VPhysicalVolume* DetectorConstruction::ConstructVolumes()
{
  if (fWorldPV) return fWorldPV;

  // --- World (root) ---
  auto sWorld = new G4Box("World", fWorldSize/2, fWorldSize/2, fWorldSize/2);
  fWorldLV = new G4LogicalVolume(sWorld, fWorldMaterial, "WorldLV");
  fWorldPV = new G4PVPlacement(nullptr, {}, fWorldLV, "WorldPV", nullptr, false, 0);

  // --- Detector (daughter, centered) ---
  auto sDet = new G4Box("Detector", fBoxSize/2, fBoxSize/2, fBoxSize/2);
  fDetLV = new G4LogicalVolume(sDet, fMaterial, "DetectorLV");
  fDetPV = new G4PVPlacement(nullptr, {}, fDetLV, "DetectorPV", fWorldLV, false, 0);

  PrintParameters();
  return fWorldPV; // return the root
}

void DetectorConstruction::PrintParameters()
{
  G4cout << "\n Detector box: " << G4BestUnit(fBoxSize, "Length")
         << "  material=" << (fMaterial ? fMaterial->GetName() : "null")
         << "\n World   box: " << G4BestUnit(fWorldSize, "Length")
         << "  material=" << (fWorldMaterial ? fWorldMaterial->GetName() : "null")
         << G4endl;
}

void DetectorConstruction::SetMaterial(const G4String& materialChoice)
{
  // Try NIST first
  G4Material* m = G4NistManager::Instance()->FindOrBuildMaterial(materialChoice, /*warning*/ false);
  // Fallback to user-defined
  if (!m) m = G4Material::GetMaterial(materialChoice, /*warning*/ false);

  if (!m) {
    G4Exception("DetectorConstruction::SetMaterial", "MyDet001", JustWarning,
                ("Material '"+materialChoice+"' not found in NIST or user-defined list").c_str());
    return;
  }

  if (m != fMaterial) {
    fMaterial = m;
    if (fDetLV) fDetLV->SetMaterial(fMaterial);
    G4RunManager::GetRunManager()->PhysicsHasBeenModified();
  }
}

void DetectorConstruction::SetSize(G4double value)
{
  fBoxSize = value;
}

void DetectorConstruction::UpdateGeometry()
{
  // Safety: ensure detector fits in world
  if (fWorldSize <= fBoxSize) {
    G4Exception("DetectorConstruction::UpdateGeometry","Geom001",JustWarning,
                "World size must be larger than detector size. Increase /testem/det/setWorldSize.");
  }

  G4GeometryManager::GetInstance()->OpenGeometry();
  G4PhysicalVolumeStore::GetInstance()->Clean();
  G4LogicalVolumeStore::GetInstance()->Clean();
  G4SolidStore::GetInstance()->Clean();

  fWorldLV = nullptr; fWorldPV = nullptr;
  fDetLV   = nullptr; fDetPV   = nullptr;

  G4RunManager::GetRunManager()->DefineWorldVolume(ConstructVolumes());
}
