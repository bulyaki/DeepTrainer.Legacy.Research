#pragma once

#include <QAbstractTableModel>

class DatasetModel : public QAbstractTableModel
{
	Q_OBJECT
public:
	explicit DatasetModel(QObject* parent = nullptr);
	bool loadCsv(const QString& path, QChar separator = ',');

	int rowCount(const QModelIndex& parent = QModelIndex()) const override;
	int columnCount(const QModelIndex& parent = QModelIndex()) const override;
	QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
	QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

private:
	QVector<QStringList> rows;
	int cols;
};


