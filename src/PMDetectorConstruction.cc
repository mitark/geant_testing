#include "PMDetectorConstruction.hh"
#include "PMSensitiveDetector.hh"

// Constructor
PMDetectorConstruction::PMDetectorConstruction() {}

// Destructor
PMDetectorConstruction::~PMDetectorConstruction() {}


G4VPhysicalVolume *PMDetectorConstruction::Construct() {
    G4bool checkOverlaps = true; // Volumes cannot overlap so that the physics works

    G4NistManager *nist = G4NistManager::Instance();
    G4Material *worldMat = nist->FindOrBuildMaterial("G4_AIR"); // world volume consists of material G4_AIR
    G4Material *leadMat = nist->FindOrBuildMaterial("G4_Pb");
    G4Material *detMat = nist->FindOrBuildMaterial("G4_SODIUM_IODIDE"); // detector material

    G4double xWorld = 1. * m; // 1 meter as a double
    G4double yWorld = 1. * m;
    G4double zWorld = 1. * m;
    
    G4Box *solidWorld = new G4Box("solidWorld", 0.5 * xWorld, 0.5 * yWorld, 0.5 * zWorld); // parameters are half the measure of the box --> 0.5 * xWorld etc.
    G4LogicalVolume *logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicWorld");
    G4VPhysicalVolume *physWorld = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicWorld, "physWorld", 0, false, 0, checkOverlaps); // first 0 = no rotation, threevector(0,0,0) = volume in the origin of the view, last 0 amount of copies of volume

    // Define the lead absorber and sensitive detector
    G4double leadThickness = 2. * mm;
    G4double leadSize = 10. * cm;
    G4Box *solidLead = new G4Box("solidLead", 0.5 * leadSize, 0.5 * leadSize, 0.5 * leadThickness);
    G4LogicalVolume *logicLead = new G4LogicalVolume(solidLead, leadMat, "logicLead");
    G4VPhysicalVolume *physLead = new G4PVPlacement(0, G4ThreeVector(0., 0., 5. * cm), logicLead, "physLead", logicWorld, false, checkOverlaps); // This one has a mother volume logicWorld, since it is inside the world

    G4VisAttributes *leadVisAttribute = new G4VisAttributes(G4Color(1.0, 0.0, 0.0, 0.5)); // RGB(1, 0, 0) is red and 0.5 is the opacity
    leadVisAttribute->SetForceSolid(true); // set the lead volume as solid object
    logicLead->SetVisAttributes(leadVisAttribute);

    G4double detectorSize = 10. * cm;
    G4Box *solidDetector = new G4Box("solidDetector", 0.5 * detectorSize, 0.5 * detectorSize, 0.5 * detectorSize);
    logicDetector = new G4LogicalVolume(solidDetector, detMat, "logicDetector");
    G4VPhysicalVolume *physDetector = new G4PVPlacement(0, G4ThreeVector(0., 0., 10.5 * cm), logicDetector, "physDetector", logicWorld, false, checkOverlaps);
    
    G4VisAttributes *detVisAtt = new G4VisAttributes(G4Color(1.0, 1.0, 0.0, 0.5));
    detVisAtt->SetForceSolid(true);
    logicDetector->SetVisAttributes(detVisAtt);

    return physWorld;
};

void PMDetectorConstruction::ConstructSDandField() {
    PMSensitiveDetector *sensDet = new PMSensitiveDetector("SensitiveDetector");
    logicDetector->SetSensitiveDetector(sensDet);
    G4SDManager::GetSDMpointer()->AddNewDetector(sensDet);
}