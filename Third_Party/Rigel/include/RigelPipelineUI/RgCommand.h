#pragma once
#include "RigelPipeline/RgPipelineJob.h"
#include <functional>
#include <map>
#include <memory>
#include <typeindex>
#include <vector>

namespace rg
{
	namespace pipelineui
	{
		/// @ingroup Pipeline
		class RIGELPIPELINEUI_API CommandContext
		{
		public:
			virtual ~CommandContext();
		};

		class Command;
		class JobEditorPanel;
		using CommandPtr = std::shared_ptr<Command>;
		using CommandContextPtr = std::shared_ptr<CommandContext>;

		enum class CommandResultStatus
		{
			Succeeded,
			Failed,
			Blocked,
			Canceled,
			Superseded,
			Busy
		};

		/// Result produced when a command actually completes.
		///
		/// This is the result observed by Command::OnComplete and used by undo/redo,
		/// history decisions, and PM post-processing such as selection fallback.
		/// @ingroup Pipeline
		struct RIGELPIPELINEUI_API CommandResult
		{
			/// True when the command completed successfully.
			bool Succeeded = false;
			/// True when the command changed domain state. A successful no-op sets this to false.
			bool Changed = false;
			/// True when the completed command may be pushed to the undo stack.
			bool Undoable = false;
			/// Detailed completion status for success, failure, block, cancel, supersede, or busy.
			CommandResultStatus Status = CommandResultStatus::Failed;
			/// Human-readable reason for blocked, failed, canceled, superseded, or busy results.
			String BlockedReason;
			/// Primary affected graph node used by PM post-processing, when available.
			PipelineToolNodeId AffectedNodeId = InvalidPipelineToolNodeId;
			/// 이름만 변경한 대상. Undo/Redo에서 선택과 편집 중인 파라미터를 유지한다.
			PipelineToolPtr NameChangedTool;

			static CommandResult accepted(bool changed);
			static CommandResult changed(bool undoable);
			static CommandResult blocked(const String& reason);
			static CommandResult failed(const String& reason);
			static CommandResult canceled(const String& reason);
			static CommandResult superseded(const String& reason);
			static CommandResult busy(const String& reason);
		};

		enum class CommandSubmitStatus
		{
			Rejected,
			Started,
			Queued,
			Busy
		};

		/// Result of submitting a command request to CommandManager.
		///
		/// This only reports whether the request was rejected, started, queued, or blocked by busy state.
		/// It does not report the command's actual execution result.
		/// @ingroup Pipeline
		struct RIGELPIPELINEUI_API CommandSubmitResult
		{
			/// True when the request was started immediately or accepted into the queue.
			bool Accepted = false;
			/// Submit-level status: rejected, started, queued, or busy.
			CommandSubmitStatus Status = CommandSubmitStatus::Rejected;
			/// True when this submit superseded an older queued command with the same coalescing key.
			bool ReplacedQueuedCommand = false;
			/// Human-readable reason when the submit request was rejected or blocked by busy state.
			String BlockedReason;

			static CommandSubmitResult accepted();
			static CommandSubmitResult queued(bool replacedQueuedCommand);
			static CommandSubmitResult rejected(const String& reason);
			static CommandSubmitResult busy(const String& reason);
		};


		/// Result returned by a registered command handler to CommandManager.
		///
		/// This reports whether the handler completed immediately, left the command
		/// pending, or rejected the request. Completed results carry a CommandResult.
		/// @ingroup Pipeline
		struct RIGELPIPELINEUI_API CommandDispatchResult
		{
			CommandDispatchResult() = default;
			CommandDispatchResult(const CommandResult& result);

			/// True when dispatch accepted the command for immediate or pending execution.
			bool Accepted = true;
			/// True when the handler started async work and will complete the command later.
			bool Pending = false;
			/// Immediate completion result when Pending is false and Accepted is true.
			CommandResult Result;
			/// Human-readable reason when dispatch rejected the command.
			String BlockedReason;

			static CommandDispatchResult completed(const CommandResult& result);
			static CommandDispatchResult pending();
			static CommandDispatchResult rejected(const String& reason);
		};

		enum class CommandExecutionPhase
		{
			Execute,
			Undo,
			Redo
		};

		enum class CommandExecutionKind
		{
			ImmediateOnly,
			PendingOnly,
			ImmediateOrPending
		};

		enum class CommandSchedulePolicy
		{
			RejectWhenBusy,
			ReplaceLatestWhenBusy,
			QueueWhenBusy
		};

		enum class CommandQueueFailurePolicy
		{
			Continue,
			StopQueue
		};

		enum class CommandSubmitOptions
		{
			None,
			BypassBusyGate
		};

		/// @ingroup Pipeline
		class RIGELPIPELINEUI_API Command
		{
		public:
			virtual ~Command();
			virtual String getCommandTypeId() const = 0;
			virtual CommandExecutionKind executionKind() const;
			virtual CommandSchedulePolicy schedulePolicy() const;
			virtual CommandQueueFailurePolicy queueFailurePolicy() const;
			virtual String coalescingKey() const;
			virtual bool canBypassBusyGate() const;

			std::function<void(Command&, const CommandResult&)> OnComplete;

		protected:
			void complete(const CommandResult& result);
			virtual void onCompletionSinkInstalled();

		private:
			friend class CommandManager;
			friend class JobEditorPanel;
			void setCompletionSink(std::function<void(Command&, const CommandResult&)> sink);
			void clearCompletionSink();

		private:
			std::function<void(Command&, const CommandResult&)> m_completionSink;
		};

		using CommandHandler = std::function<CommandDispatchResult(CommandPtr, CommandContext&, CommandExecutionPhase)>;
		template <typename TCommand>
		using TypedCommandHandler = std::function<CommandDispatchResult(std::shared_ptr<TCommand>, CommandContext&, CommandExecutionPhase)>;
		using CommandBusyProvider = std::function<bool()>;

		/// @ingroup Pipeline
		class RIGELPIPELINEUI_API CommandHandlerRegistry
		{
		public:
			template <typename TCommand>
			bool registerHandler(TypedCommandHandler<TCommand> handler)
			{
				if (nullptr == handler)
					return false;
				return registerTypedHandler(std::type_index(typeid(TCommand)),
					[handler](CommandPtr command, CommandContext& context, CommandExecutionPhase phase) {
						auto typedCommand = std::dynamic_pointer_cast<TCommand>(command);
						if (nullptr == typedCommand)
							return CommandDispatchResult::rejected(L"Invalid command type.");
						return handler(typedCommand, context, phase);
					});
			}

			void clearHandlers();

		private:
			friend class CommandManager;
			bool registerTypedHandler(std::type_index commandType, CommandHandler handler);
			bool hasHandler(CommandPtr command) const;
			bool hasHandler(std::type_index commandType) const;
			CommandDispatchResult dispatch(CommandPtr command, CommandContext& context, CommandExecutionPhase phase) const;

		private:
			std::map<std::type_index, CommandHandler> m_handlers;
		};

		/// @ingroup Pipeline
		class RIGELPIPELINEUI_API CommandExecutionGate
		{
		public:
			void setExternalBusyProvider(CommandBusyProvider provider);
			bool isBusy() const;
			bool isExternalBusy() const;
			bool isLocalBusy() const;
			bool tryBegin(bool bypassExternalBusy = false);
			void end();
			void clearLocalBusy();

		private:
			bool m_localBusy = false;
			CommandBusyProvider m_externalBusyProvider;
		};

		/// @ingroup Pipeline
		class RIGELPIPELINEUI_API CommandManager
		{
		public:
			CommandManager();
			~CommandManager();

			CommandManager(const CommandManager&) = delete;
			CommandManager& operator=(const CommandManager&) = delete;

			CommandHandlerRegistry& handlerRegistry();
			const CommandHandlerRegistry& handlerRegistry() const;
			CommandExecutionGate& gate();
			const CommandExecutionGate& gate() const;

			CommandSubmitResult submit(CommandPtr command, CommandContextPtr context, CommandSubmitOptions options = CommandSubmitOptions::None);
			bool canUndo() const;
			bool canRedo() const;
			CommandResult undo(CommandContextPtr context);
			CommandResult redo(CommandContextPtr context);
			void clearHistory();
			void resetInFlight();
			void resetInFlight(const CommandResult& completionResult);

		private:
			struct CommandSubmission
			{
				CommandPtr Command;
				CommandContextPtr Context;
			};

			bool isCommandOperationBusy() const;
			CommandResult executeHistoryCommand(CommandPtr command, CommandContextPtr context, CommandExecutionPhase phase);
			CommandSubmitResult executeSubmittedCommand(
				CommandSubmission submission,
				CommandExecutionPhase phase,
				bool releaseGate,
				bool bypassBusyGate,
				bool notifyFailureCompletion);
			void completeSubmittedCommand(CommandSubmission submission, const CommandResult& result, CommandExecutionPhase phase, bool releaseGate);
			bool completePendingCommand(CommandPtr command, const CommandResult& result, size_t generation);
			void preparePendingCompletion(CommandSubmission submission, CommandExecutionPhase phase);
			CommandSubmitResult enqueueCommand(CommandSubmission submission);
			CommandSubmitResult enqueueReplaceLatestCommand(CommandSubmission submission);
			void drainQueuedCommand();
			void stopQueuedCommands(const CommandResult& result);
			void completeQueuedCommand(CommandSubmission submission, const CommandResult& result);
			void completeCommandCallback(CommandPtr command, const CommandResult& result);
			void clearCommandCallback(CommandPtr command);

		private:
			CommandHandlerRegistry m_handlerRegistry;
			CommandExecutionGate m_gate;
			std::vector<CommandPtr> m_undoStack;
			std::vector<CommandPtr> m_redoStack;
			CommandSubmission m_inFlightSubmission;
			std::vector<CommandSubmission> m_queuedCommands;
			CommandExecutionPhase m_inFlightPhase = CommandExecutionPhase::Execute;
			size_t m_generation = 0;
			size_t m_inFlightGeneration = 0;
			bool m_completingCommand = false;
			bool m_resettingInFlight = false;
			bool m_stoppingQueue = false;
		};

		enum class RunJobCommandTargetKind
		{
			FullJob,
			Tool
		};

		/// @ingroup Pipeline
		class RIGELPIPELINEUI_API RunJobCommand final : public Command
		{
		public:
			RunJobCommand();
			RunJobCommand(PipelineToolPtr targetTool, PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId);

			static String commandTypeId();
			static std::shared_ptr<RunJobCommand> fullJob();
			static std::shared_ptr<RunJobCommand> targetTool(PipelineToolPtr targetTool, PipelineToolNodeId targetNodeId = InvalidPipelineToolNodeId);

			String getCommandTypeId() const override;
			CommandExecutionKind executionKind() const override;

			RunJobCommandTargetKind TargetKind = RunJobCommandTargetKind::FullJob;
			PipelineToolNodeId TargetNodeId = InvalidPipelineToolNodeId;
			PipelineToolPtr TargetTool;
			PipelineRunResultPtr RunResult;
		};

		/// @ingroup Pipeline
		class RIGELPIPELINEUI_API CancelRunCommand final : public Command
		{
		public:
			CancelRunCommand();

			static String commandTypeId();
			String getCommandTypeId() const override;
			bool canBypassBusyGate() const override;
		};
	}
}
