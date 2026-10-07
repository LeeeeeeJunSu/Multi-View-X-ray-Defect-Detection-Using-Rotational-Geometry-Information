#pragma once


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		///	@tparam	InternalType	Input pixel type (float or RgHalf)
		///							
		/// @brief	VolumeList provides the capability to store multiple 3D images (Volumes). 
		/// 		Rigel's reconstruction objects can reconstruct multiple ROIs that are received as input at once. 
		/// 		To store multiple ROIs, VolumeList is used.

		template <typename InternalType>
		class VolumeList : public rg::Object
		{
		public:
			using Image3DType = Image<InternalType, 3>;
			using Image3DPtr = typename Image<InternalType, 3> ::Pointer;
			using ImageInfo3DType = ImageInfo<3>;
			using ImageInfo3DPtr = typename ImageInfo<3>::Pointer;

		public:
			using Self = VolumeList;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(VolumeList);
			rgNewMacro(Self);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Create new object
			///
			/// @param	val	The pointer to the initial volume object.
			///
			/// @return	A Pointer to the new object.

			static Pointer New(Image3DPtr val) { return Pointer(new Self(val)); }



			static Pointer New(std::vector<rg::ImageInfo<3>::Pointer>& volInfoList, RgMemType memType, int devID = 0)
			{
				Pointer newObj = New();
				for (uint i = 0; i < volInfoList.size(); i++)
				{
					auto volume = Image3DType::New(memType, volInfoList[i], devID);
					volume->setName(volInfoList[i]->getName());
					newObj->add(volume);
				}
				return newObj;
			}

		public:
			/// @brief	Destructor
			virtual ~VolumeList() {}

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds new volume object
			///
			/// @param	vol	The Volume to add.

			inline void			add(Image3DPtr vol, uint geometyID = 0)
			{
				if (nullptr == vol)
					rgGenericExceptionMacro(InvalidArgument, L"Ouptut volume cannot be nullptr.");

				if (false == vol->allocated())
					rgGenericExceptionMacro(rg::InvalidArgument, rgGetString(L"ImgNotAllocYet"));


				m_volumes.push_back(vol);
				m_geometryIDs.push_back(geometyID);
			}


			/// @brief	Clears this object to its blank/initial state
			inline void			clear() {
				m_volumes.clear();
				m_geometryIDs.clear();
			}

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets an image 3D pointer using the given index
			///
			/// @param	idx	The Index to get.
			///
			/// @return	An Image3DPtr.

			inline Image3DPtr	get(uint idx) { return m_volumes[idx]; }

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets a constant image 3D pointer using the given index
			///
			/// @param	idx	The Index to get.
			///
			/// @return	A const Image3DPtr.

			inline const Image3DPtr get(uint idx) const { return m_volumes[idx]; }

			inline uint	getGeometryID(uint idx) const { return m_geometryIDs[idx]; }

			inline const std::vector<uint>& getGeometryIDList() const { return m_geometryIDs; }

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets the number of volumes
			///
			/// @return	the number of volumes

			inline size_t		size() const { return m_volumes.size(); }

			///-------------------------------------------------------------------------------------------------
			/// @brief	Returns whether the object is empty or not
			///
			/// @return	True if it is empty, false if it is not.

			inline bool			empty() const { return m_volumes.empty(); }


			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets image information list of the volume list
			///
			/// @return	The information list.

			inline std::vector<ImageInfo3DPtr> getInfoList() const {
				std::vector<ImageInfo3DPtr> infos;
				for (auto v : m_volumes)
					infos.push_back(v->getImageInfo());
				return std::move(infos);
			}

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets information list
			///
			/// @param	geometryID	Identifier for the geometry.
			///
			/// @return	The information list.

			inline std::vector<ImageInfo3DPtr> getInfoList(uint geometryID) const {
				std::vector<ImageInfo3DPtr> infos;
				for (uint i = 0; i < m_volumes.size(); i++)
				{
					if (m_geometryIDs[i] == geometryID)
						infos.push_back(m_volumes[i]->getImageInfo());
				}
				return std::move(infos);
			}


			inline std::vector<Image3DPtr> getImageList(uint geometryID) const {
				std::vector<Image3DPtr> infos;
				for (uint i = 0; i < m_volumes.size(); i++)
				{
					if (m_geometryIDs[i] == geometryID)
						infos.push_back(m_volumes[i]);
				}
				return std::move(infos);
			}

			///-------------------------------------------------------------------------------------------------
			/// @brief	Copies this object
			///
			/// @return	A Pointer.

			inline Pointer copy() const {
				Pointer newObj = New();
				for (uint i = 0; i < m_volumes.size(); i++)
					newObj->add(m_volumes[i], m_geometryIDs[i]);
				return newObj;
			}

			inline Pointer createNew() const {
				Pointer newObj = New();
				for (uint i = 0; i < m_volumes.size(); i++)
				{
					auto src = m_volumes[i];
					auto img = Image3DType::New(src->getMemType(), src->getImageInfo(), src->getDeviceID());
					newObj->add(img, m_geometryIDs[i]);
				}					
				return newObj;
			}


			inline Pointer createNew(RgMemType memType, int devID) const {
				Pointer newObj = New();
				for (uint i = 0; i < m_volumes.size(); i++)
				{
					auto src = m_volumes[i];
					auto img = Image3DType::New(memType, src->getImageInfo(), devID);
					newObj->add(img, m_geometryIDs[i]);
				}
				return newObj;
			}


		private:
			std::vector<Image3DPtr> m_volumes;
			std::vector<uint> m_geometryIDs;

		private:
			VolumeList() {}
			VolumeList(Image3DPtr val) {
				
				if (nullptr == val)
					rgGenericExceptionMacro(InvalidArgument, L"Ouptut volume cannot be nullptr.");

				if (false == val->allocated())
					rgGenericExceptionMacro(rg::InvalidArgument, rgGetString(L"ImgNotAllocYet"));

				m_volumes.push_back(val);
				m_geometryIDs.push_back(0);
			}
		};
	}
}