#pragma once
#include "GlBase.h"
#include "GlObject.h"



namespace rg
{
	namespace gl
	{
		/// @ingroup VizEnum
		/// @brief `BufferTarget` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class BufferTarget
		{
			ARRAY_BUFFER = GL_ARRAY_BUFFER, ///< ARRAY_BUFFER 옵션을 의미합니다.
			ELEMENT_ARRAY_BUFFER = GL_ELEMENT_ARRAY_BUFFER, ///< ELEMENT_ARRAY_BUFFER 옵션을 의미합니다.
			TRANSFORM_FEEDBACK_BUFFER = GL_TRANSFORM_FEEDBACK_BUFFER, ///< TRANSFORM_FEEDBACK_BUFFER 옵션을 의미합니다.
			TEXTURE_BUFFER = GL_TEXTURE_BUFFER, ///< TEXTURE_BUFFER 옵션을 의미합니다.
			ATOMIC_COUNTER_BUFFER = GL_ATOMIC_COUNTER_BUFFER, ///< ATOMIC_COUNTER_BUFFER 옵션을 의미합니다.
			COPY_READ_BUFFER = GL_COPY_READ_BUFFER, ///< COPY_READ_BUFFER 옵션을 의미합니다.
			COPY_WRITE_BUFFER = GL_COPY_WRITE_BUFFER, ///< COPY_WRITE_BUFFER 옵션을 의미합니다.
			DRAW_INDIRECT_BUFFER = GL_DRAW_INDIRECT_BUFFER, ///< DRAW_INDIRECT_BUFFER 옵션을 의미합니다.
			DISPATCH_INDIRECT_BUFFER = GL_DISPATCH_INDIRECT_BUFFER, ///< DISPATCH_INDIRECT_BUFFER 옵션을 의미합니다.
			PIXEL_PACK_BUFFER = GL_PIXEL_PACK_BUFFER, ///< PIXEL_PACK_BUFFER 옵션을 의미합니다.
			PIXEL_UNPACK_BUFFER = GL_PIXEL_UNPACK_BUFFER, ///< PIXEL_UNPACK_BUFFER 옵션을 의미합니다.
			QUERY_BUFFER = GL_QUERY_BUFFER, ///< QUERY_BUFFER 옵션을 의미합니다.
			SHADER_STORAGE_BUFFER = GL_SHADER_STORAGE_BUFFER, ///< SHADER_STORAGE_BUFFER 옵션을 의미합니다.
			UNIFORM_BUFFER = GL_UNIFORM_BUFFER ///< UNIFORM_BUFFER 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `BufferUsage` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class BufferUsage {
			STREAM_DRAW = GL_STREAM_DRAW, ///< STREAM_DRAW 옵션을 의미합니다.
			STREAM_READ = GL_STREAM_READ, ///< STREAM_READ 옵션을 의미합니다.
			STREAM_COPY = GL_STREAM_COPY, ///< STREAM_COPY 옵션을 의미합니다.
			STATIC_DRAW = GL_STATIC_DRAW, ///< STATIC_DRAW 옵션을 의미합니다.
			STATIC_READ = GL_STATIC_READ, ///< STATIC_READ 옵션을 의미합니다.
			STATIC_COPY = GL_STATIC_COPY, ///< STATIC_COPY 옵션을 의미합니다.
			DYNAMIC_DRAW = GL_DYNAMIC_DRAW, ///< DYNAMIC_DRAW 옵션을 의미합니다.
			DYNAMIC_READ = GL_DYNAMIC_READ, ///< DYNAMIC_READ 옵션을 의미합니다.
			DYNAMIC_COPY = GL_DYNAMIC_COPY ///< DYNAMIC_COPY 옵션을 의미합니다.
		};






		/// @ingroup VizClass
		/// @brief `GlBuffer` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		template <class T>
		class GlBuffer : public GlObject {
		public:
			friend class GlVertexArray;
			friend class GlTransformFeedback;
			friend class GlTextureBuffer;


			/// @brief `GlBuffer` 객체를 생성합니다.
			GlBuffer();


			/// @brief `GlBuffer` 객체를 생성합니다.
			/// @param target `target` 인자를 전달합니다.
			/// @param usage `usage` 인자를 전달합니다.
			GlBuffer(BufferTarget target, BufferUsage usage);


			/// @brief `create` 대상 객체를 생성합니다.
			/// @param target `target` 인자를 전달합니다.
			/// @param usage `usage` 인자를 전달합니다.
			void create(BufferTarget target, BufferUsage usage);



			/// @brief `capacity` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t capacity() const;



			/// @brief `size` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t size() const;


			/// @brief `assign` 작업을 수행합니다.
			/// @param data `data` 인자를 전달합니다.
			template <class A>
			void assign(const std::vector<T, A>& data);
			/// @brief `assign` 작업을 수행합니다.
			/// @param data `data` 인자를 전달합니다.
			/// @param n `n` 인자를 전달합니다.
			void assign(const T* data, const uint32_t n);
			/// @brief `assign` 작업을 수행합니다.
			/// @param other `other` 인자를 전달합니다.
			void assign(const GlBuffer<T>& other);




			/// @brief `replace` 작업을 수행합니다.
			/// @param offset `offset` 인자를 전달합니다.
			/// @param data `data` 인자를 전달합니다.
			template <class A>
			void replace(uint32_t offset, const std::vector<T, A>& data);
			/// @brief `replace` 작업을 수행합니다.
			/// @param offset `offset` 인자를 전달합니다.
			/// @param data `data` 인자를 전달합니다.
			/// @param n `n` 인자를 전달합니다.
			void replace(uint32_t offset, const T* data, const uint32_t n);

			/// @brief `insert` 작업을 수행합니다.
			/// @param offset `offset` 인자를 전달합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			void insert(uint32_t offset, const T& value);



			/// @brief `get` 값을 반환합니다.
			/// @param data `data` 인자를 전달합니다.
			void get(std::vector<T>& data);


			/// @brief `get` 값을 반환합니다.
			/// @param data `data` 인자를 전달합니다.
			/// @param start `start` 인자를 전달합니다.
			/// @param size `size` 크기 또는 길이 값을 전달합니다.
			void get(std::vector<T>& data, uint32_t start, uint32_t size);


			/// @brief `reserve` 작업을 수행합니다.
			/// @param num_elements `num_elements` 인자를 전달합니다.
			void reserve(uint32_t num_elements);




			/// @brief `resize` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param new_size `new_size` 크기 또는 길이 값을 전달합니다.
			void resize(uint32_t new_size);

			/// @brief `target` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			BufferTarget target() const;
			/// @brief `target` 작업을 수행합니다.
			/// @param BufferTarget `BufferTarget` 인자를 전달합니다.
			void target(BufferTarget);

			/// @brief `usage` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			BufferUsage usage() const;
			/// @brief `usage` 작업을 수행합니다.
			/// @param BufferUsage `BufferUsage` 인자를 전달합니다.
			void usage(BufferUsage);

			/// @brief `bind` 리소스를 현재 렌더링 상태에 바인딩합니다.
			void bind() override;
			/// @brief `release` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			void release() override;


			/// @brief `copyTo` 작업을 수행합니다.
			/// @param other `other` 인자를 전달합니다.
			/// @param other_offset `other_offset` 인자를 전달합니다.
			void copyTo(GlBuffer<T>& other, uint32_t other_offset = 0);


			/// @brief `copyTo` 작업을 수행합니다.
			/// @param offset `offset` 인자를 전달합니다.
			/// @param size `size` 크기 또는 길이 값을 전달합니다.
			/// @param other `other` 인자를 전달합니다.
			/// @param other_offset `other_offset` 인자를 전달합니다.
			void copyTo(uint32_t offset, uint32_t size, GlBuffer<T>& other, uint32_t other_offset);


			/// @brief `memorySize` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint32_t memorySize() const { return capacity_ * dataSize_; }

		protected:

			GLuint bindTransparently();


			void releaseTransparently(GLuint old_buffer);

			static GLuint boundBufferObject_;

			GLenum target_;
			size_t dataSize_{ sizeof(T) };
			GLenum usage_;

			uint32_t capacity_{ 0 };
			uint32_t size_{ 0 };
		};






		template <class T>
		GLuint GlBuffer<T>::boundBufferObject_ = 0;

		template <class T>
		GlBuffer<T>::GlBuffer() :
			target_(GL_ARRAY_BUFFER),
			usage_(GL_STATIC_DRAW)
		{
			glGenBuffers(1, &id_);
			ptr_ = std::shared_ptr<GLuint>(new GLuint(id_), [](GLuint* ptr) {
				glDeleteBuffers(1, ptr);
				delete ptr;
			});
		}


		template <class T>
		GlBuffer<T>::GlBuffer(BufferTarget target, BufferUsage usage) :
			target_(static_cast<GLenum>(target)),
			usage_(static_cast<GLenum>(usage))
		{
			glGenBuffers(1, &id_);
			ptr_ = std::shared_ptr<GLuint>(new GLuint(id_), [](GLuint* ptr) {
				glDeleteBuffers(1, ptr);
				delete ptr;
			});
		}


		template <class T>
		void GlBuffer<T>::create(BufferTarget target, BufferUsage usage)
		{
			if (target_ != (GLenum)target || usage_ != (GLenum)usage)
			{
				target_ = static_cast<GLenum>(target);
				usage_ = static_cast<GLenum>(usage);
				ptr_ = nullptr;
				glGenBuffers(1, &id_);
				ptr_ = std::shared_ptr<GLuint>(new GLuint(id_), [](GLuint* ptr) {
					glDeleteBuffers(1, ptr);
					delete ptr;
				});
			}
		}


		template <class T>
		void GlBuffer<T>::bind() {
			boundBufferObject_ = id_;
			glBindBuffer(target_, id_);
		}

		template <class T>
		void GlBuffer<T>::release() {
			boundBufferObject_ = 0;
			glBindBuffer(target_, 0);
		}


		template <class T>
		GLuint GlBuffer<T>::bindTransparently() {
			if (boundBufferObject_ == id_)
				return id_;
			glBindBuffer(target_, id_);
			return boundBufferObject_;
		}

		template <class T>
		void GlBuffer<T>::releaseTransparently(GLuint old_buffer) {
			if (old_buffer == id_) return;

			glBindBuffer(target_, old_buffer);
		}




		template <class T>
		BufferTarget GlBuffer<T>::target() const {
			return static_cast<BufferTarget>(target_);
		}

		template <class T>
		void GlBuffer<T>::target(BufferTarget t)
		{
			target_ = static_cast<GLenum>(t);
		}




		template <class T>
		BufferUsage GlBuffer<T>::usage() const {
			return static_cast<BufferUsage>(usage_);
		}

		template <class T>
		void GlBuffer<T>::usage(BufferUsage t)
		{
			usage_ = static_cast<GLenum>(t);
		}

		template <class T>
		template <class A>
		void GlBuffer<T>::assign(const std::vector<T, A>& data) {
			assign(&data[0], (uint)data.size());
		}

		template <class T>
		void GlBuffer<T>::assign(const T* data, const uint32_t n) {
			GLuint old_buffer = bindTransparently();

			if (capacity_ < n)
			{
				glBufferData(target_, dataSize_ * n, 0, usage_);
				capacity_ = n;
			}

			glBufferSubData(target_, 0, dataSize_ * n, data);
			size_ = n;

			releaseTransparently(old_buffer);

			CheckGlError();
		}

		template <class T>
		template <class A>
		void GlBuffer<T>::replace(uint32_t offset, const std::vector<T, A>& data) {
			replace(offset, &data[0], (uint)data.size());
		}

		template <class T>
		void GlBuffer<T>::replace(uint32_t offset, const T* data, const uint32_t n) {
			if (offset >= size_) return;

			GLuint old_buffer = bindTransparently();

			glBufferSubData(target_, offset * dataSize_, dataSize_ * std::min(n, size_ - offset), data);

			releaseTransparently(old_buffer);

			CheckGlError();
		}

		template <class T>
		void GlBuffer<T>::insert(uint32_t offset, const T& value) {
			replace(offset, &value, 1);
		}

		template <class T>
		void GlBuffer<T>::get(std::vector<T>& data) {
			get(data, 0, size_);
		}

		template <class T>
		void GlBuffer<T>::get(std::vector<T>& data, uint32_t start, uint32_t size) {
			size = (std::min)(size, size_ - start);

			data.clear();
			data.resize(size);

			GLuint old_buffer = bindTransparently();
			glGetBufferSubData(target_, start * dataSize_, size * dataSize_, &data[0]);
			releaseTransparently(old_buffer);
		}

		template <class T>
		void GlBuffer<T>::reserve(uint32_t num_elements) {
			if (capacity_ >= num_elements) return;

			GLuint old_buffer = bindTransparently();

			std::vector<T> data(size_);
			if (size_ > 0) {
				glGetBufferSubData(target_, 0, dataSize_ * size_, &data[0]);
			}

			glBufferData(target_, dataSize_ * num_elements, nullptr, static_cast<GLenum>(usage_));

			if (size_ > 0) {
				glBufferSubData(target_, 0, dataSize_ * size_, &data[0]);
			}

			capacity_ = num_elements;
			releaseTransparently(old_buffer);

			CheckGlError();
		}


		template <class T>
		void GlBuffer<T>::assign(const GlBuffer<T>& other) {
			reserve((uint)other.size());

			glBindBuffer(GL_COPY_READ_BUFFER, other.id_);
			glBindBuffer(GL_COPY_WRITE_BUFFER, id_);

			glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, 0, 0, dataSize_ * other.size_);

			glBindBuffer(GL_COPY_READ_BUFFER, 0);
			glBindBuffer(GL_COPY_WRITE_BUFFER, 0);

			size_ = other.size_;
		}

		template <class T>
		size_t GlBuffer<T>::size() const {
			return size_;
		}

		template <class T>
		size_t GlBuffer<T>::capacity() const {
			return capacity_;
		}

		template <class T>
		void GlBuffer<T>::resize(uint32_t new_size) {
			reserve(new_size);
			size_ = new_size;
		}



		template <class T>
		void GlBuffer<T>::copyTo(GlBuffer<T>& other, uint32_t other_offset) {
			copyTo(0, size_, other, other_offset);
		}

		template <class T>
		void GlBuffer<T>::copyTo(uint32_t offset, uint32_t size, GlBuffer<T>& other, uint32_t other_offset) {
			glBindBuffer(GL_COPY_READ_BUFFER, id_);
			glBindBuffer(GL_COPY_WRITE_BUFFER, other.id());

			glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, offset * dataSize_, other_offset * dataSize_,
				size * dataSize_);

			glBindBuffer(GL_COPY_READ_BUFFER, 0);
			glBindBuffer(GL_COPY_WRITE_BUFFER, 0);
		}
	}
}
