self.addEventListener('message', (event) => {
    const { type, id, params } = event.data;

    if (type === 'solve') {
        try {
            const result = solveBoundState(params);
            self.postMessage({
                type: 'solve_complete',
                id: id,
                result: result
            });
        } catch (error) {
            self.postMessage({
                type: 'solve_complete',
                id: id,
                error: error.message
            });
        }
    }
});

function solveBoundState(params) {
    const n_components = 4;
    const psi = new Array(n_components).fill(0).map(() => Math.random());
    
    const norm = Math.sqrt(psi.reduce((a, b) => a + b * b, 0));
    const normalized_psi = psi.map(x => x / norm);

    return {
        particle: 'custom',
        norm: norm,
        components: normalized_psi,
        probability_density: normalized_psi.map(x => x * x)
    };
}
