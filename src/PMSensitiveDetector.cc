#include "PMSensitiveDetector.hh"

PMSensitiveDetector::PMSensitiveDetector(G4String name) : G4VSensitiveDetector(name) {
    fTotalEnergyDeposited = 0.; // In the beginning the detector has no energy deposited
}

PMSensitiveDetector::~PMSensitiveDetector() {}

void PMSensitiveDetector::Initialize(G4HCofThisEvent *) {
    fTotalEnergyDeposited = 0.; // Empty the detector cache before every event
}

void PMSensitiveDetector::EndOfEvent(G4HCofThisEvent *) {
    G4cout << "Deposited energy: " << fTotalEnergyDeposited << G4endl;
}

G4bool PMSensitiveDetector::ProcessHits(G4Step *aStep, G4TouchableHistory *) {
    G4double fEnergyDeposited = aStep->GetTotalEnergyDeposit();

    if (fEnergyDeposited > 0) {
        fTotalEnergyDeposited += fEnergyDeposited;
    }

    return true;
} 