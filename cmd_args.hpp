#pragma once
#ifndef FELIX_CPP_CMD_ARGS
#define FELIX_CPP_CMD_ARGS

#include <cstdlib>
#include <format>
#include <iostream>
#include <print>
#include <string_view>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// Optional: makes the module use ANSI bold font
#ifdef CMD_ARGS_USE_BOLD
	#define BOLD_TEXT "\033[97;1m"
	#define RESET_TEXT "\033[0m"
#else
	#define BOLD_TEXT ""
	#define RESET_TEXT ""
#endif

// REQUIRED_<type>_ARG(name, flag, long_arg, label, description) - required options
	// name - field name in args_t
	// flag - short option flag (leave "" for no flag)
	// long_arg - long option name (leave "" for no long option)
	// label - option name in help print
	// description - option description in help print
#define REQUIRED_STRING_ARG(name, flag, long_arg, label, description) \
	REQUIRED_ARG(std::string, name, flag, long_arg, label, description)
#define REQUIRED_CHAR_ARG(name, flag, long_arg, label, description) \
	REQUIRED_ARG(char, name, flag, long_arg, label, description)
#define REQUIRED_INT_ARG(name, flag, long_arg, label, description) \
	REQUIRED_ARG(int, name, flag, long_arg, label, description)
#define REQUIRED_UINT_ARG(name, flag, long_arg, label, description) \
	REQUIRED_ARG(unsigned int, name, flag, long_arg, label, description)
#define REQUIRED_LONG_ARG(name, flag, long_arg, label, description) \
	REQUIRED_ARG(long, name, flag, long_arg, label, description)
#define REQUIRED_ULONG_ARG(name, flag, long_arg, label, description) \
	REQUIRED_ARG(unsigned long, name, flag, long_arg, label, description)
#define REQUIRED_LLONG_ARG(name, flag, long_arg, label, description) \
	REQUIRED_ARG(long long, name, flag, long_arg, label, description)
#define REQUIRED_ULLONG_ARG(name, flag, long_arg, label, description) \
	REQUIRED_ARG(unsigned long long, name, flag, long_arg, label, description)
#define REQUIRED_SIZE_ARG(name, flag, long_arg, label, description) \
	REQUIRED_ARG(size_t, name, flag, long_arg, label, description)
#define REQUIRED_FLOAT_ARG(name, flag, long_arg, label, description) \
	REQUIRED_ARG(float, name, flag, long_arg, label, description)
#define REQUIRED_DOUBLE_ARG(name, flag, long_arg, label, description) \
	REQUIRED_ARG(double, name, flag, long_arg, label, description)

// OPTIONAL_<type>_ARG(name, default, flag, long_arg, label, description) - optional options
	// name - field name in args_t
	// default - default value for the field
	// flag - short option flag (leave "" for no flag)
	// long_arg - long option name (leave "" for no long option)
	// label - option name in help print
	// description - option description in help print
#define OPTIONAL_STRING_ARG(name, default, flag, long_arg, label, description) \
	OPTIONAL_ARG(std::string, name, default, flag, long_arg, label, description)
#define OPTIONAL_CHAR_ARG(name, default, flag, long_arg, label, description) \
	OPTIONAL_ARG(char, name, default, flag, long_arg, label, description)
#define OPTIONAL_INT_ARG(name, default, flag, long_arg, label, description) \
	OPTIONAL_ARG(int, name, default, flag, long_arg, label, description)
#define OPTIONAL_UINT_ARG(name, default, flag, long_arg, label, description) \
	OPTIONAL_ARG(unsigned int, name, default, flag, long_arg, label, description)
#define OPTIONAL_LONG_ARG(name, default, flag, long_arg, label, description) \
	OPTIONAL_ARG(long, name, default, flag, long_arg, label, description)
#define OPTIONAL_ULONG_ARG(name, default, flag, long_arg, label, description) \
	OPTIONAL_ARG(unsigned long, name, default, flag, long_arg, label, description)
#define OPTIONAL_LLONG_ARG(name, default, flag, long_arg, label, description) \
	OPTIONAL_ARG(long long, name, default, flag, long_arg, label, description)
#define OPTIONAL_ULLONG_ARG(name, default, flag, long_arg, label, description) \
	OPTIONAL_ARG(unsigned long long, name, default, flag, long_arg, label, description)
#define OPTIONAL_SIZE_ARG(name, default, flag, long_arg, label, description) \
	OPTIONAL_ARG(size_t, name, default, flag, long_arg, label, description)
#define OPTIONAL_FLOAT_ARG(name, default, flag, long_arg, label, description) \
	OPTIONAL_ARG(float, name, default, flag, long_arg, label, description)
#define OPTIONAL_DOUBLE_ARG(name, default, flag, long_arg, label, description) \
	OPTIONAL_ARG(double, name, default, flag, long_arg, label, description)

// BOOLEAN_<default>_ARG(name, flag, long_arg, description)
// BOOLEAN_MANY_ARG(name, flag, long_arg, description)
	// name - field name in args_t
	// default - (T)rue or (F)alse value as the value set by this option
	// MANY - this flag can be set many times (the value of this option is a number)
	// flag - short option flag (leave "" for no flag)
	// long_arg - long option name (leave "" for no long option)
	// description - option description in help print
#define BOOLEAN_T_ARG(name, flag, long_arg, description) \
	BOOLEAN_ARG(name, true, flag, long_arg, description)
#define BOOLEAN_F_ARG(name, flag, long_arg, description) \
	BOOLEAN_ARG(name, false, flag, long_arg, description)

/***************************************
 *          Library internals          *
 ***************************************/

namespace cmd_args {
	
	template <typename T>
	class Acceptor {
	private:
		T* result;
		char flag_opt;
		std::string long_opt_name;
		bool has_short;
		bool has_long;
		bool is_req;
		unsigned int written;
	public:
		Acceptor(const char* short_name, const char* long_name, T* value_to_set, bool is_required) {
			if( *short_name == '\0' ) {
				has_short = false;
			} else {
				if( *short_name == '-' ) { ++short_name; }
				if( *short_name == '\0' ) {
					std::cerr << "Internal error: wrong flag name." << std::endl;
					has_short = false;
				} else {
					flag_opt = *short_name;
					has_short = true;
				}
			}
			
			if( *long_name == '\0' ) {
				has_long = false;
			} else {
				if( *long_name == '-' && *(long_name+1) == '-' ) { long_name += 2; }
				if( *long_name == '\0' ) {
					std::cerr << "Internal error: wrong long name." << std::endl;
					has_long = false;
				} else {
					long_opt_name = std::string(long_name);
					has_long = true;
				}
			}
			
			result = value_to_set;
			is_req = is_required;
			written = 0u;
		}
		
		bool accept_short(const char flag) {
			if( has_short ) {
				return (flag_opt == flag);
			} else {
				return false;
			}
		}
		
		bool accept_long(const std::string_view name) {
			if( has_long ) {
				return (long_opt_name == name);
			} else {
				return false;
			}
		}
		
		bool satisfied() const {
			if( is_req ) {
				return written == 1;
			} else {
				return true;
			}
		}
		
		void write(const std::string_view value, bool additive) { /* default = no-op */ }
		void write(bool value) { /* default = no-op */ }
	private:
		void do_write(T&& value, bool additive) {
			if( additive ) {
				if constexpr ( std::is_same_v<T, char> ) {
					// no additive
					*result = value;
				} else {
					*result += value;
				}
			} else {
				*result = value;
			}
			written += 1u;
		}
	};
	
	template<>
	void Acceptor<std::string>::write(const std::string_view value, bool additive) {
		do_write( std::string{value}, additive );
	}
	template<>
	void Acceptor<char>::write(const std::string_view value, bool additive) {
		char v = value[0];
		do_write( std::move(v), additive );
	}
	template<>
	void Acceptor<int>::write(const std::string_view value, bool additive) {
		do_write( std::atoi(value.data()), additive );
	}
	template<>
	void Acceptor<unsigned int>::write(const std::string_view value, bool additive) {
		do_write( static_cast<unsigned int>(std::atoi(value.data())), additive );
	}
	template<>
	void Acceptor<long>::write(const std::string_view value, bool additive) {
		do_write( std::atol(value.data()), additive );
	}
	template<>
	void Acceptor<unsigned long>::write(const std::string_view value, bool additive) {
		char* end = const_cast<char*>(value.data() + value.size());
		do_write( std::strtoul(value.data(), &end, 10), additive );
	}
	template<>
	void Acceptor<long long>::write(const std::string_view value, bool additive) {
		do_write( std::atoll(value.data()), additive );
	}
	template<>
	void Acceptor<unsigned long long>::write(const std::string_view value, bool additive) {
		char* end = const_cast<char*>(value.data() + value.size());
		do_write( std::strtoull(value.data(), &end, 10), additive );
	}
	template<>
	void Acceptor<float>::write(const std::string_view value, bool additive) {
		do_write( static_cast<float>(std::atof(value.data())), additive );
	}
	template<>
	void Acceptor<double>::write(const std::string_view value, bool additive) {
		do_write( std::atof(value.data()), additive );
	}
	template<>
	void Acceptor<bool>::write(bool value) {
		*result = value;
	}
	
	
	#ifdef REQUIRED_ARGS
	#define REQUIRED_ARG(...) +1
	constexpr unsigned short RequiredArgsCount = 0 REQUIRED_ARGS;
	#undef REQUIRED_ARG
	#else
	constexpr unsigned short RequiredArgsCount = 0;
	#endif
	#ifdef OPTIONAL_ARGS
	#define OPTIONAL_ARG(...) +1
	constexpr unsigned short OptionalArgsCount = 0 OPTIONAL_ARGS;
	#undef OPTIONAL_ARG
	#else
	constexpr unsigned short OptionalArgsCount = 0;
	#endif
	#ifdef BOOLEAN_ARGS
	#define BOOLEAN_ARG(...) +1
	#define BOOLEAN_MANY_ARG(...) +1
	constexpr unsigned short BooleanArgsCount = 0 BOOLEAN_ARGS;
	#undef BOOLEAN_ARG
	#undef BOOLEAN_MANY_ARG
	#else
	constexpr unsigned short BooleanArgsCount = 0;
	#endif
	
	
	/***************************************
	 *          Args_t type                *
	 ***************************************/
	struct Args_t {
		#ifdef REQUIRED_ARGS
		#define REQUIRED_ARG(type, name, ...) type name;
		REQUIRED_ARGS
		#undef REQUIRED_ARG
		#endif
		
		#ifdef OPTIONAL_ARGS
		#define OPTIONAL_ARG(type, name, ...) type name;
		OPTIONAL_ARGS
		#undef OPTIONAL_ARG
		#endif
		
		#ifdef BOOLEAN_ARGS
		#define BOOLEAN_ARG(name, ...) bool name;
		#define BOOLEAN_MANY_ARG(name, ...) unsigned int name;
		BOOLEAN_ARGS
		#undef BOOLEAN_ARG
		#undef BOOLEAN_MANY_ARG
		#endif
	};
	
	Args_t init_args() {
		return {
			#ifdef REQUIRED_ARGS
			#define REQUIRED_ARG(type, name, ...) .name = type{},
			REQUIRED_ARGS
			#undef REQUIRED_ARG
			#endif
			
			#ifdef OPTIONAL_ARGS
			#define OPTIONAL_ARG(type, name, default, ...) .name = type{default},
			OPTIONAL_ARGS
			#undef OPTIONAL_ARG
			#endif
			
			#ifdef BOOLEAN_ARGS
			#define BOOLEAN_ARG(name, value, ...) .name = (! value),
			#define BOOLEAN_MANY_ARG(name, ...) .name = 0u,
			BOOLEAN_ARGS
			#undef BOOLEAN_ARG
			#undef BOOLEAN_MANY_ARG
			#endif
		};
	}
	
	/***************************************
	 *  Command-line arguments parsing     *
	 ***************************************/
	
	bool parse(int argc, char** argv, Args_t& args, std::vector<std::string>& errors) {
		using namespace std::literals;
		
		if( argc <= 0 || argv == nullptr ) { return true; }
		
		#ifdef REQUIRED_ARGS
		#define REQUIRED_ARG(type, name, flag, long_arg, ...) \
			Acceptor name ## _acc {flag, long_arg, &(args.name), true};
		REQUIRED_ARGS
		#undef REQUIRED_ARG
		#endif
		
		#ifdef OPTIONAL_ARGS
		#define OPTIONAL_ARG(type, name, default, flag, long_arg, ...) \
			Acceptor name ## _acc {flag, long_arg, &(args.name), false};
		OPTIONAL_ARGS
		#undef OPTIONAL_ARG
		#endif
		
		#ifdef BOOLEAN_ARGS
		#define BOOLEAN_ARG(name, value, flag, long_arg, ...) \
			Acceptor name ## _acc {flag, long_arg, &(args.name), false};
		#define BOOLEAN_MANY_ARG(name, flag, long_arg, ...) \
			Acceptor name ## _acc {flag, long_arg, &(args.name), false};
		BOOLEAN_ARGS
		#undef BOOLEAN_ARG
		#undef BOOLEAN_MANY_ARG
		#endif
		
		bool more_than_once = false;
		for(int i=1; i<argc; ++i) {
			std::string_view arg{argv[i]};
			
			if( arg.starts_with("--"sv) ) { // long args
				arg.remove_prefix(2);
				
				#ifdef BOOLEAN_ARGS
				#define BOOLEAN_ARG(name, value, ...) \
					if( name ## _acc .accept_long(arg) ) { \
						name ## _acc .write(value); \
						continue; \
					}
				#define BOOLEAN_MANY_ARG(name, ...) \
					if( name ## _acc .accept_long(arg) ) { \
						name ## _acc .write("1"sv, true); \
						continue; \
					}
				
				BOOLEAN_ARGS
				#undef BOOLEAN_ARG
				#undef BOOLEAN_MANY_ARG
				#endif
				
				std::string_view param{};
				if( arg.contains("="sv) ) {
					auto pos = arg.find("="sv);
					param = arg.substr(pos+1);
					arg = arg.substr(0, pos);
				} else {
					if( (i+1) < argc ) {
						param = std::string_view{argv[++i]};
					}
				}
				
				#ifdef REQUIRED_ARGS
				#define REQUIRED_ARG(type, name, ...) \
					if( name ## _acc .accept_long(arg) ) { \
						if( param.empty() ) { \
							errors.push_back(std::format("Argument --{} requires a value.", arg)); \
							continue; \
						} \
						name ## _acc .write(param, false); \
						if( ! name ## _acc .satisfied() ) { \
							errors.push_back(std::string{"Required argument specified more than once."}); \
							more_than_once = true; \
						} \
						continue; \
					}
				
				REQUIRED_ARGS
				#undef REQUIRED_ARG
				#endif
				
				#ifdef OPTIONAL_ARGS
				#define OPTIONAL_ARG(type, name, ...) \
				if( name ## _acc .accept_long(arg) ) { \
						if( param.empty() ) { \
							errors.push_back(std::format("Argument --{} requires a value.", arg)); \
							continue; \
						} \
						name ## _acc .write(param, false); \
						continue; \
					}
				
				OPTIONAL_ARGS
				#undef OPTIONAL_ARG
				#endif
				
				errors.push_back(std::format("Unrecognized --{} argument.", arg));
			} else if( arg.starts_with("-"sv) ) { // short args
				arg.remove_prefix(1);
				
				while( ! arg.empty() ) {
					#ifdef BOOLEAN_ARGS
					#define BOOLEAN_ARG(name, value, ...) \
						if( name ## _acc .accept_short(arg[0]) ) { \
							name ## _acc .write(value); \
							arg.remove_prefix(1); \
							continue; \
						}
					#define BOOLEAN_MANY_ARG(name, ...) \
						if( name ## _acc .accept_short(arg[0]) ) { \
							name ## _acc .write("1"sv, true); \
							arg.remove_prefix(1); \
							continue; \
						}
					
					BOOLEAN_ARGS
					#undef BOOLEAN_ARG
					#undef BOOLEAN_MANY_ARG
					#endif
					
					#ifdef REQUIRED_ARGS
					#define REQUIRED_ARG(type, name, ...) \
						if( name ## _acc .accept_short(arg[0]) ) { \
							char arg_name = arg[0]; \
							arg.remove_prefix(1); \
							if( arg.empty() && (i+1) < argc ) { \
								arg = std::string_view{argv[++i]}; \
							} \
							if( arg.empty() ) { \
								errors.push_back(std::format("Argument -{} requires a value.", arg_name)); \
								break; \
							} \
							name ## _acc .write(arg, false); \
							if( ! name ## _acc .satisfied() ) { \
								errors.push_back(std::string{"Required argument specified more than once."}); \
								more_than_once = true; \
							} \
							break; \
						}
					
					REQUIRED_ARGS
					#undef REQUIRED_ARG
					#endif
					
					#ifdef OPTIONAL_ARGS
					#define OPTIONAL_ARG(type, name, ...) \
						if( name ## _acc .accept_short(arg[0]) ) { \
							char arg_name = arg[0]; \
							arg.remove_prefix(1); \
							if( arg.empty() && (i+1) < argc ) { \
								arg = std::string_view{argv[++i]}; \
							} \
							if( arg.empty() ) { \
								errors.push_back(std::format("Argument -{} requires a value.", arg_name)); \
								break; \
							} \
							name ## _acc .write(arg, false); \
							break; \
						}
					
					OPTIONAL_ARGS
					#undef OPTIONAL_ARG
					#endif
					
					errors.push_back(std::format("Unrecognized -{} argument.", arg[0]));
					arg.remove_prefix(1);
				}
			} else { //unknown args
				errors.push_back(std::format("Unrecognized parameter: {}.", arg));
			}
		}
		
		#ifdef REQUIRED_ARGS
			#define REQUIRED_ARG(type, name, ...) \
				all_satisfied = all_satisfied && name ## _acc .satisfied();
		bool all_satisfied = true;
		REQUIRED_ARGS
		if( ! all_satisfied && ! more_than_once ) {
			errors.push_back(std::string{"Not enough required arguments specified."});
		}
		#undef REQUIRED_ARG
		#endif
		
		return (errors.empty());
	}
	
	/***************************************
	 *          Help page printer          *
	 ***************************************/
	
	void print_help(const char* program_name) {
		std::vector<std::string> arg_names{};
		std::vector<std::string> arg_desc{};
		size_t max_length = 0;
		bool space_needed = false;
		std::string spaces{};
		
		std::print(BOLD_TEXT "USAGE:" RESET_TEXT " {}  ", program_name);
		#ifdef REQUIRED_ARGS
		#define REQUIRED_ARG(type_, name_, flag, long_arg, label, ...) \
			{ \
				std::string_view short_n{flag}; \
				std::string_view long_n{long_arg}; \
				std::string_view pipe{(!short_n.empty() && !long_n.empty()) ? " | " : ""}; \
				std::print("{}<{}{}{} <" label ">>", std::exchange( space_needed, true ) ? " " : "", short_n, pipe, long_n); \
			}
		REQUIRED_ARGS
		#undef REQUIRED_ARG
		#endif
		
		#ifdef OPTIONAL_ARGS
		#define OPTIONAL_ARG(type_, name_, default_, flag, long_arg, label, ...) \
			{ \
				std::string_view short_n{flag}; \
				std::string_view long_n{long_arg}; \
				std::string_view pipe{(!short_n.empty() && !long_n.empty()) ? " | " : ""}; \
				std::print("{}[{}{}{} <" label ">]", std::exchange( space_needed, true ) ? " " : "", short_n, pipe, long_n); \
			}
		OPTIONAL_ARGS
		#undef OPTIONAL_ARG
		#endif
		
		#ifdef BOOLEAN_ARGS
		#define BOOLEAN_ARG(name_, val_, flag, long_arg, ...) \
			{ \
				std::string_view short_n{flag}; \
				std::string_view long_n{long_arg}; \
				std::string_view pipe{(!short_n.empty() && !long_n.empty()) ? " | " : ""}; \
				std::print("{}[{}{}{}]", std::exchange( space_needed, true ) ? " " : "", short_n, pipe, long_n); \
			}
		#define BOOLEAN_MANY_ARG(name, flag, long_arg, ...) \
			{ \
				std::string_view short_n{flag}; \
				std::string_view long_n{long_arg}; \
				std::string_view pipe{(!short_n.empty() && !long_n.empty()) ? " | " : ""}; \
				std::print("{}[{}{}{} ...]", std::exchange( space_needed, true) ? " " : "", short_n, pipe, long_n); \
			}
		BOOLEAN_ARGS
		#undef BOOLEAN_ARG
		#undef BOOLEAN_MANY_ARG
		#endif
		std::print("\n\n");
		
		#ifdef REQUIRED_ARGS
		#define REQUIRED_ARG(type_, name_, flag, long_arg, label, description) \
			{ \
				std::string short_n{flag}; \
				std::string long_n{long_arg}; \
				std::string pipe{(!short_n.empty() && !long_n.empty()) ? " | " : ""}; \
				if( !short_n.empty() ) { short_n += std::string{" <" label ">"}; } \
				if( !long_n.empty() ) { long_n += std::string{" <" label ">"};} \
				\
				arg_names.push_back(short_n + pipe + long_n); \
				auto len = arg_names.back().length(); \
				max_length = (len > max_length) ? len : max_length; \
				arg_desc.push_back(std::string{description}); \
			}
		
		std::print(BOLD_TEXT "REQUIRED ARGUMENTS:" RESET_TEXT "\n");
		max_length = 0;
		REQUIRED_ARGS
		spaces = std::string(max_length, ' ', std::string::allocator_type{});
		for(unsigned short i = 0; i<RequiredArgsCount; ++i) {
			std::print("\t{}{}    {}\n", arg_names[i], spaces.substr(arg_names[i].length()), arg_desc[i]);
		}
		#undef REQUIRED_ARG
		#endif
		
		#ifdef OPTIONAL_ARGS
		#define OPTIONAL_ARG(type, name_, default_val, flag, long_arg, label, description) \
			{ \
				std::string short_n{flag}; \
				std::string long_n{long_arg}; \
				std::string pipe{(!short_n.empty() && !long_n.empty()) ? " | " : ""}; \
				if( !short_n.empty() ) { short_n += std::string{" <" label ">"}; } \
				if( !long_n.empty() ) { long_n += std::string{" <" label ">"};} \
				\
				arg_names.push_back(short_n + pipe + long_n); \
				auto len = arg_names.back().length(); \
				max_length = (len > max_length) ? len : max_length; \
				arg_desc.push_back(std::string{description} + std::format(" (default: {})", type{default_val})); \
			}
		
		std::print(BOLD_TEXT "OPTIONAL ARGUMENTS:" RESET_TEXT "\n");
		max_length = 0; arg_names.clear(); arg_desc.clear();
		OPTIONAL_ARGS
		spaces = std::string(max_length, ' ', std::string::allocator_type{});
		for(unsigned short i = 0; i<OptionalArgsCount; ++i) {
			std::print("\t{}{}    {}\n", arg_names[i], spaces.substr(arg_names[i].length()), arg_desc[i]);
		}
		#undef OPTIONAL_ARG
		#endif
		
		#ifdef BOOLEAN_ARGS
		#define BOOLEAN_ARG(name_, val_, flag, long_arg, description) \
			{ \
				std::string short_n{flag}; \
				std::string long_n{long_arg}; \
				std::string pipe{(!short_n.empty() && !long_n.empty()) ? " | " : ""}; \
				\
				arg_names.push_back(short_n + pipe + long_n); \
				auto len = arg_names.back().length(); \
				max_length = (len > max_length) ? len : max_length; \
				arg_desc.push_back(std::string{description}); \
			}
		#define BOOLEAN_MANY_ARG(name_, flag, long_arg, description) \
			{ \
				std::string short_n{flag}; \
				std::string long_n{long_arg}; \
				std::string pipe{(!short_n.empty() && !long_n.empty()) ? " | " : ""}; \
				\
				arg_names.push_back(short_n + pipe + long_n + " (multiple)"); \
				auto len = arg_names.back().length(); \
				max_length = (len > max_length) ? len : max_length; \
				arg_desc.push_back(std::string{description}); \
			}
		
		std::print(BOLD_TEXT "BOOLEAN ARGUMENTS:" RESET_TEXT "\n");
		max_length = 0; arg_names.clear(); arg_desc.clear();
		BOOLEAN_ARGS
		spaces = std::string(max_length, ' ', std::string::allocator_type{});
		for(unsigned short i = 0; i<BooleanArgsCount; ++i) {
			std::print("\t{}{}    {}\n", arg_names[i], spaces.substr(arg_names[i].length()), arg_desc[i]);
		}
		#undef BOOLEAN_ARG
		#undef BOOLEAN_MANY_ARG
		#endif
	}
	
};//! namespace cmd_args
#undef BOLD_TEXT
#undef RESET_TEXT

#endif /* !FELIX_CPP_CMD_ARGS */
