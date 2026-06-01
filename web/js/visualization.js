// Three.js based 3D wavefunction visualization

class WavefunctionVisualizer {
    constructor(container) {
        this.container = container;
        this.scene = null;
        this.camera = null;
        this.renderer = null;
        this.mesh = null;
        this.initializeThreeJS();
    }

    initializeThreeJS() {
        // Scene setup
        this.scene = new THREE.Scene();
        this.scene.background = new THREE.Color(0x1a1a2e);

        // Camera
        const width = this.container.clientWidth;
        const height = this.container.clientHeight;
        this.camera = new THREE.PerspectiveCamera(75, width / height, 0.1, 1000);
        this.camera.position.set(10, 10, 10);
        this.camera.lookAt(0, 0, 0);

        // Renderer
        this.renderer = new THREE.WebGLRenderer({ antialias: true, alpha: true });
        this.renderer.setSize(width, height);
        this.renderer.setPixelRatio(window.devicePixelRatio);
        this.container.innerHTML = '';
        this.container.appendChild(this.renderer.domElement);

        // Lighting
        const light1 = new THREE.DirectionalLight(0xffffff, 0.8);
        light1.position.set(10, 10, 10);
        this.scene.add(light1);

        const light2 = new THREE.AmbientLight(0x505050);
        this.scene.add(light2);

        // Grid helper
        const gridHelper = new THREE.GridHelper(20, 20, 0x444444, 0x222222);
        this.scene.add(gridHelper);

        // Start animation loop
        this.animate();

        // Handle window resize
        window.addEventListener('resize', () => this.onWindowResize());
    }

    render(wavefunction) {
        // Remove previous mesh if exists
        if (this.mesh) {
            this.scene.remove(this.mesh);
        }

        // Create geometry for wavefunction visualization
        const geometry = new THREE.IcosahedronGeometry(3, 16);
        
        // Color based on probability density
        const colors = [];
        const density = wavefunction.probability_density || [1, 1, 1, 1];
        const maxDensity = Math.max(...density);
        
        for (let i = 0; i < geometry.attributes.position.count; i++) {
            const idx = i % density.length;
            const value = Math.min(1, density[idx] / maxDensity);
            
            // Create color gradient (blue to red)
            const color = new THREE.Color();
            color.setHSL(0.7 - value * 0.5, 1, 0.5);
            colors.push(color.r, color.g, color.b);
        }
        
        geometry.setAttribute('color', new THREE.BufferAttribute(new Float32Array(colors), 3));

        const material = new THREE.MeshPhongMaterial({
            vertexColors: true,
            emissive: 0x111111,
            shininess: 100
        });

        this.mesh = new THREE.Mesh(geometry, material);
        this.scene.add(this.mesh);
    }

    animate() {
        requestAnimationFrame(() => this.animate());

        if (this.mesh) {
            this.mesh.rotation.x += 0.001;
            this.mesh.rotation.y += 0.002;
        }

        this.renderer.render(this.scene, this.camera);
    }

    onWindowResize() {
        const width = this.container.clientWidth;
        const height = this.container.clientHeight;
        this.camera.aspect = width / height;
        this.camera.updateProjectionMatrix();
        this.renderer.setSize(width, height);
    }
}
