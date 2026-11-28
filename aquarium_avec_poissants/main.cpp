        ////////////////On commence par vider les buffers///////////////
        renderer.Clear();
        renderer.Draw(va, o, shader);

        aquarium.update();
        poissons = aquarium.get_poissons();

        for (int i = 0; i < poissons_objets.size(); i++) {
            poissons_objets[i]->position = poissons[i].get_position() - demiDimensions;

            m = poissons_objets[i]->getModelMatrix();
            mvp = p*v*m;
            shader.setUniformMat4f("MVP", mvp);
            renderer.Draw(va, *poissons_objets[i], shader);
        }
