
all	:	../descartes
	../descartes test.pl
	../descartes objtest.cat
	@if command -v python3 >/dev/null 2>&1; then \
		python3 httpd_test.py; \
	else \
		echo "python3 not found: skipping httpd_test.py"; \
	fi
	@if command -v python3 >/dev/null 2>&1; then \
		python3 webui_test.py; \
	else \
		echo "python3 not found: skipping webui_test.py"; \
	fi

