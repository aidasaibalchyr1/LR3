.PHONY: all test lint benchmark coverage html clean
all:
	cargo build
test:
	cargo test --lib
lint:
	cargo clippy --all-targets -- -D warnings
benchmark:
	cargo bench --bench benchmark
coverage:
	cargo llvm-cov --lib --html --output-dir coverage_report --ignore-filename-regex 'tests[.]rs' --fail-under-lines 85
html:
	xdg-open coverage_report/html/index.html
clean:
	cargo clean
	rm -rf coverage_report
