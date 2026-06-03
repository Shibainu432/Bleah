class BleahApp {
    constructor() {
        this.solver = new SolverClient();
        this.visualizer = null;
        this.currentWavefunction = null;
        this.initializeUI();
    }

    initializeUI() {
        document.getElementById('btn-proton').addEventListener('click', () => this.loadPreset('proton'));
        document.getElementById('btn-neutron').addEventListener('click', () => this.loadPreset('neutron'));
        document.getElementById('btn-pion').addEventListener('click', () => this.loadPreset('pion'));
        document.getElementById('btn-kaon').addEventListener('click', () => this.loadPreset('kaon'));

        document.getElementById('btn-solve').addEventListener('click', () => this.solve());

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
                'mu-R': 2.0,
                'ext-momentum': 0.0,
                'wilson-disp': 0.0
            },
            neutron: {
                'const-u-mass': 0.363,
                'const-d-mass': 0.363,
                'const-s-mass': 0.563,
                'alpha-s': 0.118,
                'mu-R': 2.0,
                'ext-momentum': 0.0,
                'wilson-disp': 0.0
            },
            pion: {
                'const-u-mass': 0.220,
                'const-d-mass': 0.220,
                'const-s-mass': 0.563,
                'alpha-s': 0.118,
                'mu-R': 2.0,
                'ext-momentum': 0.0,
                'wilson-disp': 0.0
            },
            kaon: {
                'const-u-mass': 0.363,
                'const-d-mass': 0.363,
                'const-s-mass': 0.563,
                'alpha-s': 0.118,
                'mu-R': 2.0,
                'ext-momentum': 0.0,
                'wilson-disp': 0.0
            }
        };

        const preset = presets[particleName] || {};
        Object.entries(preset).forEach(([key, value]) => {
            const element = document.getElementById(key);
            if (element) element.value = value;
        });
    }

    async solve() {
        this.updateStatus('Computing wavefunction...');
        try {
            const params = this.getParameters();
            this.currentWavefunction = await this.solver.solve(params);
            this.visualizer.render(this.currentWavefunction);
            this.updateStatus('Computation complete!');
        } catch (error) {
            this.updateStatus('Error: ' + error.message);
        }
    }

    getParameters() {
        return {
            constituent_u_mass: parseFloat(document.getElementById('const-u-mass').value),
            constituent_d_mass: parseFloat(document.getElementById('const-d-mass').value),
            const_s_mass: parseFloat(document.getElementById('const-s-mass').value),
            alpha_s: parseFloat(document.getElementById('alpha-s').value),
            mu_R: parseFloat(document.getElementById('mu-R').value),
            external_momentum: parseFloat(document.getElementById('ext-momentum').value),
            wilson_displacement: parseFloat(document.getElementById('wilson-disp').value)
        };
    }

    updateStatus(message) {
        document.getElementById('status').innerHTML = '<p>' + message + '</p>';
    }
}

document.addEventListener('DOMContentLoaded', () => {
    window.app = new BleahApp();
});
