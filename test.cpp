#include <iostream>
#include <iomanip>
#include <string>
#include <string_view>

#define BOOLEAN_ARGS \
	BOOLEAN_T_ARG(help, "-h", "--help", "Prints this help message and exits") \
	BOOLEAN_T_ARG(set_T, "-t", "--set-true", "Flag sets true value") \
	BOOLEAN_F_ARG(set_F, "-f", "--set-false", "Flag sets false value") \
	BOOLEAN_MANY_ARG(many_bool, "-m", "--many", "Flag that can be set multiple times")

#define REQUIRED_ARGS \
	REQUIRED_INT_ARG(integer, "-i", "--int-value", "integer", "Required integer value")

#define OPTIONAL_ARGS \
	OPTIONAL_SIZE_ARG(size_value, 70, "-s", "--size-value", "size", "Optional size_t value") \
	OPTIONAL_FLOAT_ARG(float_value, 3.14, "-F", "", "float", "Optional float value")

#define CMD_ARGS_USE_BOLD

#include "cmd_args.hpp"

int main(int argc, char** argv) {
	auto args = cmd_args::init_args();
	std::vector<std::string> errors{};
	
	if(! cmd_args::parse(argc, argv, args, errors) || args.help ) {
		if( !errors.empty() && !args.help ) {
			std::cout << "Error parsing command-line arguments:\n";
			for(auto& err : errors) {
				std::cout << "\t" << err << "\n";
			}
			std::cout << std::endl;
		}
		cmd_args::print_help(argv[0]);
		return (errors.empty() || args.help ? 0 : 1);
	}
	std::cout << "set_T = " << std::boolalpha << args.set_T << std::endl;
	std::cout << "set_F = " << std::boolalpha << args.set_F << std::endl;
	std::cout << "many_bool = " << args.many_bool << std::endl;
	std::cout << "integer = " << args.integer << std::endl;
	std::cout << "size_value = " << args.size_value << std::endl;
	std::cout << "float_value = " << args.float_value << std::endl;
	
	return 0;
}
