# ============================
#   Makefile – Projet ft_irc
# ============================

NAME        = irc_server
SRC_DIR     = src
OBJ_DIR     = obj

SRC         = $(SRC_DIR)/main.cpp \
              $(SRC_DIR)/bot.cpp \
              $(SRC_DIR)/Chanel.cpp \
              $(SRC_DIR)/Client.cpp \
              $(SRC_DIR)/IRC_Server.cpp \
              $(SRC_DIR)/Parsing.cpp

OBJ         = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRC))
CC          = c++
CFLAGS      = -Wall -Wextra -Werror -std=c++98 -I$(LIBFT_DIR) -I/usr/include
LDFLAGS     =

GREEN       = \033[0;32m
YELLOW      = \033[1;33m
BLUE        = \033[0;34m
RED         = \033[0;31m
RESET       = \033[0m

TOTAL       := $(words $(SRC))
BAR_LENGTH  = 20

# ============================
#   Rules
# ============================

all: banner $(NAME)

banner:
	@printf "$(GREEN)\n"
	@printf "███████╗████████╗     ██╗██████╗  ██████╗ \n"
	@printf "██╔════╝╚══██╔══╝     ██║██╔══██╗██╔════╝ \n"
	@printf "█████╗     ██║        ██║██████╔╝██║      \n"
	@printf "██╔══╝     ██║        ██║██╔═██║ ██║      \n"
	@printf "██║        ██║        ██║██║  ██╗╚██████╗ \n"
	@printf "╚═╝        ╚═╝        ╚═╝╚═╝  ╚═╝ ╚═════╝ \n"
	@printf "$(RESET)\n"

$(NAME):  $(OBJ)
	@$(CC) $(OBJ) -o $@ $(CFLAGS) $(LDFLAGS)
	@printf "$(GREEN)🔥 ft_irc compiled successfully 🔥$(RESET)\n"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@$(eval COUNT=$(shell echo $$(($(COUNT)+1))))
	@PROG=$$(($(COUNT)*$(BAR_LENGTH)/$(TOTAL))); \
	printf "$(BLUE)["; \
	i=0; \
	while [ $$i -lt $(BAR_LENGTH) ]; do \
		if [ $$i -lt $$PROG ]; then printf "█"; else printf "░"; fi; \
		i=$$((i+1)); \
	done; \
	printf "] %d%% Compiling: %s$(RESET)\n" $$(( $(COUNT)*100/$(TOTAL) )) "$<"; \
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -rf $(OBJ_DIR)
	@printf "$(YELLOW)🧹 object files removed$(RESET)\n"

fclean: clean
	@rm -f $(NAME)
	@printf "$(RED)🗑 executable removed$(RESET)\n"

re: fclean all

.PHONY: all clean fclean re banner

# # ============================
# #   Makefile – Projet IRC
# # ============================

# # Nom de l'exécutable
# NAME        = irc_server

# # Dossiers
# SRCDIR      = src
# INCDIR      = include
# OBJDIR      = obj

# # Compilateur & flags
# CXX         = c++
# CXXFLAGS    = -Wall -Wextra -Werror -std=c++98 -fsanitize=undefined,address -I$(INCDIR) -MMD -MP
# LDFLAGS     = -fsanitize=undefined,address

# # Sources / Objets / Dépendances (auto)
# SRCS        = $(wildcard $(SRCDIR)/*.cpp)
# OBJS        = $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SRCS))
# DEPS        = $(OBJS:.o=.d)

# # Couleurs (optionnel)
# GREEN       = \033[1;32m
# RED         = \033[1;31m
# YELLOW      = \033[1;33m
# RESET       = \033[0m

# # ============================
# #   Règles
# # ============================

# all: $(NAME)

# $(NAME): $(OBJS)
# 	@echo "$(YELLOW)🔧 Édition des liens...$(RESET)"
# 	@$(CXX) $(OBJS) $(LDFLAGS) -o $(NAME)
# 	@echo "$(GREEN)✅ Build OK : $(NAME)$(RESET)"

# # Compilation des .cpp -> .o (avec génération des .d)
# $(OBJDIR)/%.o: $(SRCDIR)/%.cpp
# 	@mkdir -p $(OBJDIR)
# 	@$(CXX) $(CXXFLAGS) -c $< -o $@
# 	@echo "$(GREEN)✔ $<$(RESET)"

# clean:
# 	@echo "$(RED)🧹 Suppression des objets...$(RESET)"
# 	@rm -f $(OBJS) $(DEPS)

# fclean: clean
# 	@echo "$(RED)🗑 Suppression de l'exécutable...$(RESET)"
# 	@rm -f $(NAME)

# re: fclean all

# # Exécuter le binaire (facultatif)
# run: $(NAME)
# 	@./$(NAME)

# # Inclure les dépendances générées (silencieusement si absentes)
# -include $(DEPS)

# .PHONY: all clean fclean re run
