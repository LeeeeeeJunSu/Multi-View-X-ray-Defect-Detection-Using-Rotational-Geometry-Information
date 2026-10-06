#pragma once


namespace rg
{
	namespace rad
	{
		template<
			typename ModelT,
			typename MetaT,
			typename PolicyT
		>
		class ModelDatabaseT
		{
		public:
			using Self = ModelDatabaseT<ModelT, MetaT, PolicyT>;
			using ModelPtr = std::shared_ptr<ModelT>;
			rgNewMacro(Self);
			

		public:
			// -----------------------------
			// 초기화
			// -----------------------------
			bool initialize(const rg::String& directory)
			{
				m_directory = directory;
				m_modelTable.clear();

				rg::Directory dir(static_cast<std::wstring>(directory));
				if (!dir.exists() || !dir.isDirectory())
					return false;

				dir.allowExt(L"ini");
				dir.listDir();

				for (std::size_t i = 0; i < dir.size(); ++i)
				{
					rg::File file = dir.getFile(i);
					rg::String filename(file.getFileName());

					MetaT meta;
					if (!PolicyT::parseFilename(filename, meta))
						continue;

					meta.filename = filename;
					meta.fullpath =
						rg::String(file.getAbsolutePath());

					m_modelTable[meta.material].push_back(meta);
				}
				return true;
			}

			// -----------------------------
			// 추가 + 직렬화
			// -----------------------------
			bool addModel(const ModelPtr& model, bool overwrite = false)
			{
				if (!model)
					return false;

				rg::Directory::ensureExists(
					static_cast<std::wstring>(m_directory));

				rg::String filename =
					PolicyT::makeFilename(model.get());

				rg::String fullpath =
					m_directory + rg::String(L"/") + filename;

				const bool exists =
					rg::File::exists(fullpath);

				if (exists && !overwrite)
					return false;

				//rgSerialize(fullpath, model);
				model->saveToIni(fullpath);

				if (!exists)
				{
					MetaT meta;
					PolicyT::parseFilename(filename, meta);
					meta.filename = filename;
					meta.fullpath = fullpath;

					m_modelTable[meta.material].push_back(meta);
				}
				return true;
			}

			// -----------------------------
			// 로드
			// -----------------------------
			ModelPtr loadModel(const MetaT& meta) const
			{
				if (meta.fullpath.empty())
					return nullptr;

				const std::wstring path =
					static_cast<std::wstring>(meta.fullpath);

				if (!rg::File::exists(path))
					return nullptr;

				auto model = ModelT::New();
				model->loadFromIni(path);
				return model;
				//return rgDeserialize<ModelPtr>(path);
			}

			ModelPtr loadModelByFilename(
				const rg::String& filename) const
			{
				for (const auto& kv : m_modelTable)
				{
					for (const auto& meta : kv.second)
					{
						if (meta.filename == filename)
							return loadModel(meta);
					}
				}
				return nullptr;
			}

			// -----------------------------
			// 조회
			// -----------------------------
			const std::vector<MetaT>&
				getModelsByMaterial(
					const rg::String& material) const
			{
				static const std::vector<MetaT> empty;
				auto it = m_modelTable.find(material);
				if (it == m_modelTable.end())
					return empty;
				return it->second;
			}

			std::vector<MetaT> getAllModels() const
			{
				std::vector<MetaT> result;
				for (const auto& kv : m_modelTable)
				{
					result.insert(
						result.end(),
						kv.second.begin(),
						kv.second.end());
				}
				return result;
			}

			bool contains(const MetaT& meta) const
			{
				if (meta.fullpath.empty())
					return false;

				for (const auto& kv : m_modelTable)
				{
					for (const auto& m : kv.second)
					{
						if (m.fullpath == meta.fullpath)
							return true;
					}
				}
				return false;
			}

			bool containsFilename(
				const rg::String& filename) const
			{
				for (const auto& kv : m_modelTable)
				{
					for (const auto& m : kv.second)
					{
						if (m.filename == filename)
							return true;
					}
				}
				return false;
			}

			rg::String getDirectory() const
			{
				return m_directory;
			}

			// -----------------------------
			// 제거
			// -----------------------------
			bool removeModel(
				const rg::String& material,
				size_t index)
			{
				auto it = m_modelTable.find(material);
				if (it == m_modelTable.end())
					return false;

				if (index >= it->second.size())
					return false;

				const MetaT& meta = it->second[index];

				if (!meta.fullpath.empty())
				{
					rg::Directory::remove(
						static_cast<std::wstring>(meta.fullpath),
						false);
				}

				it->second.erase(it->second.begin() + index);

				if (it->second.empty())
					m_modelTable.erase(it);

				return true;
			}

			bool removeModel(const MetaT& meta)
			{
				if (meta.fullpath.empty())
					return false;

				for (auto it = m_modelTable.begin();
					it != m_modelTable.end(); ++it)
				{
					auto& vec = it->second;
					for (size_t i = 0; i < vec.size(); ++i)
					{
						if (vec[i].fullpath == meta.fullpath)
							return removeModel(it->first, i);
					}
				}
				return false;
			}

			size_t removeModels(
				const std::vector<MetaT>& metas)
			{
				if (metas.empty())
					return 0;

				std::set<std::wstring> targets;
				for (const auto& m : metas)
				{
					if (!m.fullpath.empty())
						targets.insert(
							static_cast<std::wstring>(m.fullpath));
				}

				size_t removed = 0;

				for (auto it = m_modelTable.begin();
					it != m_modelTable.end(); )
				{
					auto& vec = it->second;
					for (auto vit = vec.begin();
						vit != vec.end(); )
					{
						const std::wstring path =
							static_cast<std::wstring>(vit->fullpath);

						if (targets.count(path) > 0)
						{
							if (!vit->fullpath.empty())
								rg::Directory::remove(path, false);

							vit = vec.erase(vit);
							++removed;
						}
						else
						{
							++vit;
						}
					}

					if (vec.empty())
						it = m_modelTable.erase(it);
					else
						++it;
				}
				return removed;
			}

			bool removeModelByFilename(
				const rg::String& filename)
			{
				for (auto it = m_modelTable.begin();
					it != m_modelTable.end(); ++it)
				{
					auto& vec = it->second;
					for (size_t i = 0; i < vec.size(); ++i)
					{
						if (vec[i].filename == filename)
							return removeModel(it->first, i);
					}
				}
				return false;
			}

			void clear(bool removeFiles = false)
			{
				if (removeFiles)
				{
					for (const auto& kv : m_modelTable)
					{
						for (const auto& meta : kv.second)
						{
							if (!meta.fullpath.empty())
							{
								rg::Directory::remove(
									static_cast<std::wstring>(meta.fullpath),
									false);
							}
						}
					}
				}
				m_modelTable.clear();
			}

			// -----------------------------
			// 통계 / 열거
			// -----------------------------
			size_t getTotalModelCount() const
			{
				size_t sum = 0;
				for (const auto& kv : m_modelTable)
					sum += kv.second.size();
				return sum;
			}

			size_t getModelCount(
				const rg::String& material) const
			{
				auto it = m_modelTable.find(material);
				if (it == m_modelTable.end())
					return 0;
				return it->second.size();
			}

			std::vector<rg::String> getMaterials() const
			{
				std::vector<rg::String> mats;
				for (const auto& kv : m_modelTable)
					mats.push_back(kv.first);
				return mats;
			}

			const MetaT& getModelMeta(
				const rg::String& material,
				size_t index) const
			{
				return m_modelTable.at(material).at(index);
			}

		protected:
			rg::String m_directory;
			std::map<
				rg::String,
				std::vector<MetaT>
			> m_modelTable;
		};
	}
}