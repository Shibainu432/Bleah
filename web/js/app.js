// Main application controller

class BleahApp {
    constructor() {
        this.solver = new SolverClient();
        this.visualizer = null;
        this.currentWavefunction = null;
        this.initializeUI();
    }

    initializeUI() {
        // Preset buttons
        document.getElementById('btn-proton').addEventListener('click', () => this.loadPreset('proton'));
        document.getElementById('btn-neutron').addEventListener('click', () => this.loadPreset('neutron'));
        document.getElementById('btn-pion').addEventListener('click', () => this.loadPreset('pion'));
        document.getElementById('btn-kaon').addEventListener('click', () => this.loadPreset('kaon'));

        // Solve button
        document.getElementById('btn-solve').addEventListener('click', () => this.solve());

        // Initialize Three.js visualizer
        const container = document.getElementById('canvas-container');
        this.visualizer = new WavefunctionVisualizer(container);
    }

    loadPreset(particleName) {
        const presets = {
            proton: {
                'const-u-mass': 0.363,
                'const-d-mass': 0.363,
                'const-s-mass': 0.563,
                'alpha-s': 0.118,
                'mu-R': 2.0
            },
            neutron: {
                'const-u-mass': 0.363,
                'const-d-mass': 0.363,
                'const-s-mass': 0.563,
                'alpha-s': 0.118,
                'mu-R': 2.0
            },
            pion: {
                'const-u-mass': 0.220,
                'const-d-mass': 0.220,
                'const-s-mass': 0.563,
                'alpha-s': 0.118,
                'mu-R': 1.5
            },
            kaon: {
                'const-u-mass': 0.220,
                'const-d-mass': 0.220,
                'const-s-mass': 0.520,
                'alpha-s': 0.118,
                'mu-R': 1.5
            }
        };

        const preset = presets[particleName] || {};
        Object.entries(preset).forEach(([key, value]) => {
            const element = document.getElementById(key);
            if (element) element.value = value;
        });

        this.updateStatus(`${particleName.charAt(0).toUpperCase() + particleName.slice(1)} preset loaded`);
    }

    async solve() {
        this.updateStatus('Computing wavefunction...');
        const statusDiv = document.getElementById('status');
        statusDiv.classList.add('computing');

        try {
            const params = this.getParameters();
            this.currentWavefunction = await this.solver.solve(params);
            this.visualizer.render(this.currentWavefunction);
            this.updateStatus('Computation complete!');
        } catch (error) {
            this.updateStatus(`Error: ${error.message}`);
        } finally {
            statusDiv.classList.remove('computing');
        }
    }

    getParameters() {
        return {
            constituent_u_mass: parseFloat(document.getElementById('const-u-mass').value),
            constituent_d_mass: parseFloat(document.getElementById('const-d-mass').value),
            constituent_s_mass: parseFloat(document.getElementById('const-s-mass').value),
            alpha_s: parseFloat(document.getElementById('alpha-s').value),
            mu_R: parseFloat(document.getElementById('mu-R').value),
            external_momentum: parseFloat(document.getElementById('ext-momentum').value),
            wilson_displacement: parseFloat(document.getElementById('wilson-disp').value),
            grid_points: parseInt(document.getElementById('grid-points').value),
            grid_max: parseFloat(document.getElementById('grid-max').value)
        };
    }

    updateStatus(message) {
        document.getElementById('status').innerHTML = `<p>${message}</p><p>${new Date().toLocaleTimeString()}</p>`;
    }
}

// Initialize app when DOM is ready
document.addEventListener('DOMContentLoaded', () => {
    window.app = new BleahApp();
});
