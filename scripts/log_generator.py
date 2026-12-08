import logging
import time
import random
import argparse
from pathlib import Path


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("mode", choices=["single", "directory"],
                        nargs="?", default="single")
    args = parser.parse_args()

    log_directory = Path(__file__).resolve().parent.parent / "logs"

    if args.mode == "single":
        log_files = [log_directory / "server.log"]
    else:
        log_directory = log_directory / "directory_test"
        log_files = [
            log_directory / "SanDiego-server.log",
            log_directory / "LosAngeles-server.log"
        ]

    log_directory.mkdir(parents=True, exist_ok=True)

    current_file = 0
    message_count = 0
    switch_interval = 8

    def configure_logging():
        logging.basicConfig(
            filename=log_files[current_file],
            format="%(asctime)s %(levelname)s %(message)s",
            filemode="a",
            level=logging.DEBUG,
            force=True
        )

        print(f"Writing to: {log_files[current_file]}")

    configure_logging()

    log_functions = [
        logging.info,
        logging.debug,
        logging.warning,
        logging.error,
        logging.critical
    ]

    log_messages = {
        "info": [
            "Client Connected"
        ],
        "debug": [
            "Processing Request",
            "Checking Configuration"
        ],
        "warning": [
            "High Memory Usage",
            "High CPU Usage",
            "Low Disk Space"
        ],
        "error": [
            "Database Connection Failed",
            "File not found"
        ],
        "critical": [
            "Server Disconnected",
            "Server Error"
        ]
    }

    logging.info("Server Connected")

    try:
        while True:
            if args.mode == "directory" and message_count == switch_interval:

                current_file = (current_file + 1) % len(log_files)

                configure_logging()

                logging.info(
                    f"Switched to {log_files[current_file].name}"
                )

                message_count = 0

            selected_function = random.choice(log_functions)
            message = random.choice(
                log_messages[selected_function.__name__]
            )

            selected_function(message)

            print(f"{selected_function.__name__}: {message}")

            message_count += 1
            time.sleep(1)

    except KeyboardInterrupt:
        print("\nLog generation stopped.")

    finally:
        logging.shutdown()


if __name__ == "__main__":
    main()