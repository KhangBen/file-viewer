import logging
import time
import random

def main():
    logging.basicConfig(filename="../logs/server1.log",
                        format = "%(asctime)s %(levelname)s %(message)s",
                        filemode = 'a' # appending to file change to 'a'
                        )

    logger = logging.getLogger()
    logger.setLevel(logging.DEBUG)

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


    logging.info("Sever Connected")

    while (True):
        selected_function = random.choice(log_functions)
        message = random.choice(log_messages[selected_function.__name__])
        selected_function(message)
        print(f"{selected_function.__name__}: {message}")
        # time.sleep(random.randint(1, 2))
        time.sleep(1)


if __name__ == "__main__":
    main()