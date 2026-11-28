#include "PMPrimaryGenerator.hh"

PMPrimaryGenerator::PMPrimaryGenerator() {
    fParticleGun = new G4ParticleGun(1); // Only one particle per event

    // Particle position
    G4double x = 0. * m;
    G4double y = 0. * m;
    G4double z = 0. * m; 

    G4ThreeVector pos(x, y, z);

    // Particle direction
    G4double px = 0.; // To-do: does this need units
    G4double py = 0.;
    G4double pz = 1.;

    G4ThreeVector mom(px, py, pz);

    // Particle type
    G4ParticleTable *particleTable = G4ParticleTable::GetParticleTable();
    G4ParticleDefinition *particle = particleTable->FindParticle("gamma"); // Finds a gamma quantum from the particletable

    fParticleGun->SetParticlePosition(pos);
    fParticleGun->SetParticleMomentumDirection(mom);
    fParticleGun->SetParticleEnergy(1. * MeV);
    fParticleGun->SetParticleDefinition(particle);
}

PMPrimaryGenerator::~PMPrimaryGenerator() {
    delete fParticleGun;
}

void PMPrimaryGenerator::GeneratePrimaries(G4Event *anEvent) {
    // Create vertex
    fParticleGun->GeneratePrimaryVertex(anEvent); // The function that "shoots" a particle
}