# Contributing to Bleah

Thank you for your interest in contributing! This document provides guidelines and instructions.

## Code of Conduct

Be respectful, inclusive, and professional. All contributors are expected to maintain scientific integrity.

## Getting Started

1. Fork the repository
2. Create a feature branch: `git checkout -b feature/my-feature`
3. Make your changes
4. Test thoroughly
5. Submit a pull request

## Development Setup

```bash
# Clone your fork
git clone https://github.com/YOUR_USERNAME/Bleah.git
cd Bleah

# Create development environment
python -m venv venv
source venv/bin/activate  # or `venv\Scripts\activate` on Windows

# Install development dependencies
pip install -e .[dev]
pip install pytest pytest-cov flake8 mypy

# Build C++ components
mkdir build && cd build
cmake .. -DENABLE_PYTHON_BINDINGS=ON
make -j$(nproc)
```

## Code Style

### C++
- Use C++17 standard
- Follow Google C++ style guide
- Use 4-space indentation
- Prefix member variables with `_`
- Use `const` and `constexpr` liberally

### Python
- Follow PEP 8
- Use type hints
- Document with docstrings
- Use 4-space indentation

### JavaScript
- Use 2-space indentation
- Use const/let, not var
- Add JSDoc comments for functions

## Testing

### C++ Tests
```bash
cd build
cmake .. -DENABLE_TESTS=ON
make test
```

### Python Tests
```bash
pytest tests/
pytest tests/ --cov=bleah  # With coverage
```

### Web Tests
- Manual testing in browser
- Check browser console for errors
- Test on mobile browsers

## Pull Request Process

1. **Update documentation** if behavior changes
2. **Add tests** for new features
3. **Run full test suite**: `pytest`, C++ tests, linting
4. **Keep commits logical** and well-documented
5. **Reference any related issues**
6. **Provide clear PR description** explaining changes

### PR Title Format
- `feat: Add feature description`
- `fix: Fix bug description`
- `docs: Update documentation`
- `refactor: Improve code structure`
- `test: Add or update tests`
- `perf: Improve performance`

## Contribution Areas

### High Priority
- [ ] GPU acceleration via CUDA/HIP
- [ ] Additional particle presets (Lambda, Sigma, etc.)
- [ ] Performance optimizations
- [ ] Documentation improvements

### Medium Priority
- [ ] WebAssembly compilation
- [ ] Advanced visualization features
- [ ] More sophisticated potentials
- [ ] Batch solving API

### Low Priority
- [ ] Additional export formats
- [ ] Plotting utilities
- [ ] Educational examples

## Issues

### Reporting Bugs

1. **Check if already reported** on GitHub Issues
2. **Provide minimal reproducible example**:
   ```python
   from bleah import LametSolver
   solver = LametSolver()
   # Your code here
   ```
3. **Include system information**:
   - OS and version
   - Python/C++ compiler versions
   - Full error traceback
4. **Expected vs. actual behavior**

### Feature Requests

1. **Check existing requests**
2. **Describe use case**
3. **Provide examples** if possible
4. **Label appropriately**

## Documentation

- Update README for user-facing changes
- Update ARCHITECTURE.md for structural changes
- Add docstrings to new functions
- Include examples for new features

## Performance

When optimizing:
1. **Profile first**: Use `gprof`, `perf`, `py-spy`
2. **Benchmark**: Before and after measurements
3. **Document**: Explain optimization trade-offs
4. **Preserve accuracy**: Don't sacrifice correctness

## Licensing

All contributions must be compatible with MIT License. By contributing, you agree your code will be licensed under MIT.

## Questions?

Open a discussion on GitHub or reach out to maintainers.

Thank you for contributing to Bleah!
