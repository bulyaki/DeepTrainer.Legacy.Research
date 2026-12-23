#include "DatasetModel.h"
#include <QFile>
#include <QTextStream>

DatasetModel::DatasetModel(QObject* parent)
	: QAbstractTableModel(parent), cols(0)
{
}

bool DatasetModel::loadCsv(const QString& path, QChar separator)
{
	QFile f(path);
	if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
		return false;
	QTextStream in(&f);
	QVector<QStringList> newRows;
	int maxCols = 0;
	while (!in.atEnd())
	{
		const QString line = in.readLine();
		if (line.trimmed().isEmpty()) continue;
        if (newRows.isEmpty() && line.contains(';')) separator = ';';
		QStringList parts = line.split(separator, Qt::KeepEmptyParts);
		if (maxCols && maxCols != parts.size()) return false;
        maxCols = static_cast<int>(parts.size());
		newRows.append(parts);
	}
	if (newRows.isEmpty()) return false;
	beginResetModel();
	rows = std::move(newRows);
	cols = maxCols;
	endResetModel();
	return true;
}

int DatasetModel::rowCount(const QModelIndex& parent) const
{
	if (parent.isValid()) return 0;
	return rows.size();
}

int DatasetModel::columnCount(const QModelIndex& parent) const
{
	if (parent.isValid()) return 0;
	return cols;
}

QVariant DatasetModel::data(const QModelIndex& index, int role) const
{
	if (!index.isValid() || role != Qt::DisplayRole) return QVariant();
	const int r = index.row();
	const int c = index.column();
	if (r < 0 || r >= rows.size()) return QVariant();
	const auto& row = rows[r];
	return c < row.size() ? row[c] : QVariant();
}

QVariant DatasetModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role != Qt::DisplayRole) return QVariant();
	if (orientation == Qt::Horizontal) return QString("Col %1").arg(section);
	return QString::number(section);
}


