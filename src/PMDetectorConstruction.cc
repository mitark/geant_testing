#include "PMDetectorConstruction.hh"

// Constructor
PMDetectorConstruction::PMDetectorConstruction() {}

// Destructor
PMDetectorConstruction::~PMDetectorConstruction() {}


G4VPhysicalVolume *PMDetectorConstruction::Construct() {
    G4bool checkOverlaps = true; // Volumes cannot overlap so that the physics works

    G4NistManager *nist = G4NistManager::Instance();
    G4Material *worldMat = nist->FindOrBuildMaterial("G4_AIR"); // world volume consists of material G4_AIR

    G4double xWorld = 1. * m; // 1 meter as a double
    G4double yWorld = 1. * m;
    G4double zWorld = 1. * m;
    
    G4Box *solidWorld = new G4Box("solidWorld", 0.5 * xWorld, 0.5 * yWorld, 0.5 * zWorld); // parameters are half the measure of the box --> 0.5 * xWorld etc.
    G4LogicalVolume *logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicWorld");
    G4VPhysicalVolume *physWorld = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicWorld, "physWorld", 0, false, 0, checkOverlaps); // first 0 = no rotation, threevector(0,0,0) = volume in the origin of the view, last 0 amount of copies of volume

    return physWorld;
};